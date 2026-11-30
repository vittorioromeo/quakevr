// ad_player.cpp -- the game code of QuakeC's ad/ad_player.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_player.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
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
constexpr int weaponframe = 52;
constexpr int ad_walkframe = 3033;
constexpr int frame = 30;
constexpr int cnt = 519;
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int ad_air_finished = 3049;
constexpr int owner = 95;
constexpr int ad_bubble_count = 3050;
constexpr int ad_axhitme = 3046;
constexpr int ad_pain_finished = 3035;
constexpr int lip = 528;
constexpr int noise = 101;
constexpr int deadflag = 61;
constexpr int ad_gibbed = 3232;
constexpr int takedamage = 59;
constexpr int height = 536;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int angles = 19;
constexpr int ideal_yaw = 85;
constexpr int angles_y = 20;
constexpr int health = 48;
constexpr int weaponmodel = 51;
constexpr int view_ofs = 62;
constexpr int flags = 76;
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
} // namespace

namespace qc
{

// ad/ad_player.qc:67
float ad_frame_pause ()
{
	QCPP_ENTERF(10626, 4);
	// if (ad_intermission_running > 0 || ad_cinematic_running > 0) return ad_TRUE;
	if ((G->ad_intermission_running > 0.0f) || (G->ad_cinematic_running > 0.0f))
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_player.qc:85
void ad_player_axe1 ()
{
	QCPP_ENTERF(10627, 2);
	float t0;
	// void() ad_player_axe1 = [$axatt1, ad_player_axe2 ] {if (!ad_frame_pause()) self.weaponframe=1;};
	QCPP_STATE(119.0f, G->ad_player_axe2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507282, 1.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:86
void ad_player_axe2 ()
{
	QCPP_ENTERF(10628, 2);
	float t0;
	// void() ad_player_axe2 = [$axatt2, ad_player_axe3 ] {if (!ad_frame_pause()) self.weaponframe=2;};
	QCPP_STATE(120.0f, G->ad_player_axe3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507289, 2.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:87
void ad_player_axe3 ()
{
	QCPP_ENTERF(10629, 2);
	float t0;
	// void() ad_player_axe3 = [$axatt3, ad_player_axe4 ] {if (!ad_frame_pause()) {self.weaponframe=3;ad_W_FireAxe();} };
	QCPP_STATE(121.0f, G->ad_player_axe4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507296, 3.0f);
		qc::ad_W_FireAxe();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:88
void ad_player_axe4 ()
{
	QCPP_ENTERF(10630, 2);
	float t0;
	// void() ad_player_axe4 = [$axatt4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=4;};
	QCPP_STATE(122.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507304, 4.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:90
void ad_player_axeb1 ()
{
	QCPP_ENTERF(10631, 2);
	float t0;
	// void() ad_player_axeb1 = [$axattb1, ad_player_axeb2 ] {if (!ad_frame_pause()) self.weaponframe=5;};
	QCPP_STATE(125.0f, G->ad_player_axeb2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507311, 5.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:91
void ad_player_axeb2 ()
{
	QCPP_ENTERF(10632, 2);
	float t0;
	// void() ad_player_axeb2 = [$axattb2, ad_player_axeb3 ] {if (!ad_frame_pause()) self.weaponframe=6;};
	QCPP_STATE(126.0f, G->ad_player_axeb3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507318, 6.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:92
void ad_player_axeb3 ()
{
	QCPP_ENTERF(10633, 2);
	float t0;
	// void() ad_player_axeb3 = [$axattb3, ad_player_axeb4 ] {if (!ad_frame_pause()) {self.weaponframe=7;ad_W_FireAxe();} };
	QCPP_STATE(127.0f, G->ad_player_axeb4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507325, 7.0f);
		qc::ad_W_FireAxe();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:93
void ad_player_axeb4 ()
{
	QCPP_ENTERF(10634, 2);
	float t0;
	// void() ad_player_axeb4 = [$axattb4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=8;};
	QCPP_STATE(128.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507333, 8.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:95
void ad_player_axec1 ()
{
	QCPP_ENTERF(10635, 2);
	float t0;
	// void() ad_player_axec1 = [$axattc1, ad_player_axec2 ] {if (!ad_frame_pause()) self.weaponframe=9;};
	QCPP_STATE(131.0f, G->ad_player_axec2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507340, 9.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:96
void ad_player_axec2 ()
{
	QCPP_ENTERF(10636, 2);
	float t0;
	// void() ad_player_axec2 = [$axattc2, ad_player_axec3 ] {if (!ad_frame_pause()) self.weaponframe=10;};
	QCPP_STATE(132.0f, G->ad_player_axec3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507347, 10.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:97
void ad_player_axec3 ()
{
	QCPP_ENTERF(10637, 2);
	float t0;
	// void() ad_player_axec3 = [$axattc3, ad_player_axec4 ] {if (!ad_frame_pause()) {self.weaponframe=11;ad_W_FireAxe();} };
	QCPP_STATE(133.0f, G->ad_player_axec4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507354, 11.0f);
		qc::ad_W_FireAxe();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:98
void ad_player_axec4 ()
{
	QCPP_ENTERF(10638, 2);
	float t0;
	// void() ad_player_axec4 = [$axattc4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=12;};
	QCPP_STATE(134.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507362, 12.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:100
void ad_player_axed1 ()
{
	QCPP_ENTERF(10639, 2);
	float t0;
	// void() ad_player_axed1 = [$axattd1, ad_player_axed2 ] {if (!ad_frame_pause()) self.weaponframe=13;};
	QCPP_STATE(137.0f, G->ad_player_axed2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507369, 13.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:101
void ad_player_axed2 ()
{
	QCPP_ENTERF(10640, 2);
	float t0;
	// void() ad_player_axed2 = [$axattd2, ad_player_axed3 ] {if (!ad_frame_pause()) self.weaponframe=14;};
	QCPP_STATE(138.0f, G->ad_player_axed3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507376, 14.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:102
void ad_player_axed3 ()
{
	QCPP_ENTERF(10641, 2);
	float t0;
	// void() ad_player_axed3 = [$axattd3, ad_player_axed4 ] {if (!ad_frame_pause()) {self.weaponframe=15;ad_W_FireAxe();} };
	QCPP_STATE(139.0f, G->ad_player_axed4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507383, 15.0f);
		qc::ad_W_FireAxe();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:103
void ad_player_axed4 ()
{
	QCPP_ENTERF(10642, 2);
	float t0;
	// void() ad_player_axed4 = [$axattd4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=16;};
	QCPP_STATE(140.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507391, 16.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:105
void ad_player_axee1 ()
{
	QCPP_ENTERF(10643, 2);
	float t0;
	// void() ad_player_axee1 = [$axattd1, ad_player_axee2 ] {if (!ad_frame_pause()) self.weaponframe=17;};
	QCPP_STATE(137.0f, G->ad_player_axee2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507398, 17.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:106
void ad_player_axee2 ()
{
	QCPP_ENTERF(10644, 2);
	float t0;
	// void() ad_player_axee2 = [$axattd2, ad_player_axee3 ] {if (!ad_frame_pause()) self.weaponframe=18;};
	QCPP_STATE(138.0f, G->ad_player_axee3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507405, 18.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:107
void ad_player_axee3 ()
{
	QCPP_ENTERF(10645, 2);
	float t0;
	// void() ad_player_axee3 = [$axattd3, ad_player_axee4 ] {if (!ad_frame_pause()) {self.weaponframe=19;ad_W_FireAxe();} };
	QCPP_STATE(139.0f, G->ad_player_axee4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507412, 19.0f);
		qc::ad_W_FireAxe();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:108
void ad_player_axee4 ()
{
	QCPP_ENTERF(10646, 2);
	float t0;
	// void() ad_player_axee4 = [$axattd4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=20;};
	QCPP_STATE(140.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507420, 20.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:111
void ad_player_stand1 ()
{
	QCPP_ENTERF(10647, 2);
	float t0;
	// void() ad_player_stand1 =[ $axstnd1, ad_player_stand1 ] {
	QCPP_STATE(17.0f, G->ad_player_stand1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	QSETF(G->self, fld::weaponframe, 507428, 0.0f);
	// if (self.velocity_x || self.velocity_y) {
	t0 = E(G->self)->velocity.x;
	if (t0 || E(G->self)->velocity.y)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 507435, 0.0f);
		// ad_player_run();
		qc::ad_player_run();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.weapon == ad_IT_AXE) {
	if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// if (self.ad_walkframe >= 12) self.ad_walkframe = 0;
		if (E(G->self)->ad_walkframe >= 12.0f)
		{
			QSETF(G->self, fld::ad_walkframe, 507445, 0.0f);
		}
		// self.frame = $axstnd1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 507449, 17.0f + E(G->self)->ad_walkframe);
		// else {
		// if (self.ad_walkframe >= 5) self.ad_walkframe = 0;
	}
	else
	{
		if (E(G->self)->ad_walkframe >= 5.0f)
		{
			QSETF(G->self, fld::ad_walkframe, 507455, 0.0f);
		}
		// self.frame = $stand1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 507459, 12.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 507463, E(G->self)->ad_walkframe + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:134
void ad_player_run ()
{
	QCPP_ENTERF(10648, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// void() ad_player_run =[ $rockrun1, ad_player_run ] {
	QCPP_STATE(6.0f, G->ad_player_run);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe = ad_IDLE_WEAPON_FRAME;
	QSETF(G->self, fld::weaponframe, 507471, 0.0f);
	// if (!self.velocity_x && !self.velocity_y) {
	t0 = !E(G->self)->velocity.x;
	if (QI(t0))
	{
		t1 = !E(G->self)->velocity.y;
	}
	if (t0 && t1)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 507480, 0.0f);
		// ad_player_stand1();
		qc::ad_player_stand1();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.weapon == ad_IT_AXE) {
	if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// if (self.ad_walkframe >= 6) self.ad_walkframe = 0;
		if (E(G->self)->ad_walkframe >= 6.0f)
		{
			QSETF(G->self, fld::ad_walkframe, 507490, 0.0f);
		}
		// self.frame = $axrun1 + self.ad_walkframe;
		t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 507493));
		QCPP_STOREP(QI(t1), QI(E(G->self)->ad_walkframe));
		// else {
		// if (self.ad_walkframe >= 6) self.ad_walkframe = 0;
	}
	else
	{
		if (E(G->self)->ad_walkframe >= 6.0f)
		{
			QSETF(G->self, fld::ad_walkframe, 507499, 0.0f);
		}
		// self.frame = self.frame + self.ad_walkframe;
		t0 = E(G->self)->frame + E(G->self)->ad_walkframe;
		t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 507504));
		QCPP_STOREP(QI(t1), QI(t0));
		// if ((self.ad_walkframe == 2 || self.ad_walkframe == 5) &&
	}
	t0 = E(G->self)->ad_walkframe == 2.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->ad_walkframe == 5.0f;
	}
	t0 = t0 || t1;
	if (QI(t0))
	{
		// self.flags & ad_FL_ONGROUND) {
		t1 = (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	}
	if (t0 && t1)
	{
		// self.cnt = fabs(self.velocity_x + self.velocity_y);
		F(OFS_RETURN) = qbi::fabs(E(G->self)->velocity.x + E(G->self)->velocity.y);
		QSETF(G->self, fld::cnt, 507521, F(OFS_RETURN));
		// if (self.cnt > 50) ad_monster_footstep(ad_FALSE);
		if (E(G->self)->cnt > 50.0f)
		{
			qc::ad_monster_footstep(G->cVR_OffHand);
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 507530, E(G->self)->ad_walkframe + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:167
void ad_player_run_nofeet ()
{
	QCPP_ENTERF(10649, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// void() ad_player_run_nofeet =[ $rockrun1, ad_player_run ] {
	QCPP_STATE(6.0f, G->ad_player_run);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe = ad_IDLE_WEAPON_FRAME;
	QSETF(G->self, fld::weaponframe, 507538, 0.0f);
	// if (!self.velocity_x && !self.velocity_y) {
	t0 = !E(G->self)->velocity.x;
	if (QI(t0))
	{
		t1 = !E(G->self)->velocity.y;
	}
	if (t0 && t1)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 507547, 0.0f);
		// ad_player_stand1();
		qc::ad_player_stand1();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.weapon == ad_IT_AXE) {
	if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// if (self.ad_walkframe >= 6) self.ad_walkframe = 0;
		if (E(G->self)->ad_walkframe >= 6.0f)
		{
			QSETF(G->self, fld::ad_walkframe, 507557, 0.0f);
		}
		// self.frame = $axrun1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 507560, E(G->self)->ad_walkframe);
		// else {
		// if (self.ad_walkframe >= 6) self.ad_walkframe = 0;
	}
	else
	{
		if (E(G->self)->ad_walkframe >= 6.0f)
		{
			QSETF(G->self, fld::ad_walkframe, 507566, 0.0f);
		}
		// self.frame = self.frame + self.ad_walkframe;
		t0 = E(G->self)->frame + E(G->self)->ad_walkframe;
		QSETF(G->self, fld::frame, 507571, t0);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 507575, E(G->self)->ad_walkframe + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:194
void ad_remoteplayer_run (int ad_targ)
{
	QCPP_ENTERF(10650, 3);
	int ad_tself;
	// ad_tself = self; self = ad_targ;
	ad_tself = G->self;
	G->self = ad_targ;
	// ad_player_run_nofeet();
	qc::ad_player_run_nofeet();
	// self = ad_tself;
	G->self = ad_tself;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:208
void ad_player_ghreset ()
{
	QCPP_ENTERF(10651, 2);
	float t0;
	// void() ad_player_ghreset =[$axattd1, ad_player_grapple2] {
	QCPP_STATE(137.0f, G->ad_player_grapple2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME; };
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507587, G->TRUE_);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:213
void ad_player_grapple1 ()
{
	QCPP_ENTERF(10652, 2);
	float t0;
	// void() ad_player_grapple1 =[$axattd1, ad_player_grapple2] {
	QCPP_STATE(137.0f, G->ad_player_grapple2);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe=1; ad_W_FireGrapple();};
	QSETF(G->self, fld::weaponframe, 507595, 1.0f);
	qc::ad_W_FireGrapple();
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:216
void ad_player_grapple2 ()
{
	QCPP_ENTERF(10653, 2);
	float t0;
	// void() ad_player_grapple2 =[$axattd2, ad_player_grapple3] {
	QCPP_STATE(138.0f, G->ad_player_grapple3);
	// if (!ad_frame_pause()) self.weaponframe=2;};
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507603, 2.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:219
void ad_player_grapple3 ()
{
	QCPP_ENTERF(10654, 2);
	float t0;
	// void() ad_player_grapple3 =[$axattd3, ad_player_grapple3] {
	QCPP_STATE(139.0f, G->ad_player_grapple3);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe=2;
	QSETF(G->self, fld::weaponframe, 507611, 2.0f);
	// if (!self.ad_gh_hookout) { ad_player_grapple5(); return; }
	if (!QI(E(G->self)->ad_gh_hookout))
	{
		qc::ad_player_grapple5();
		QCPP_LEAVE(); return;
	}
	// ad_GrappleHook_Distance();
	qc::ad_GrappleHook_Distance();
	// if (self.ad_gh_hookdist >= self.ad_hookent.ad_gh_minbeam) {
	if (E(G->self)->ad_gh_hookdist >= E(E(G->self)->ad_hookent)->ad_gh_minbeam)
	{
		// if (self.ad_gh_onhook) { ad_player_grapple4(); return; }
		if (E(G->self)->ad_gh_onhook != 0.0f)
		{
			qc::ad_player_grapple4();
			QCPP_LEAVE(); return;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:228
void ad_player_grapple4 ()
{
	QCPP_ENTERF(10655, 2);
	float t0;
	// void() ad_player_grapple4 =[$deathc4, ad_player_grapple4] {
	QCPP_STATE(73.0f, G->ad_player_grapple4);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe=2;
	QSETF(G->self, fld::weaponframe, 507634, 2.0f);
	// if (!self.ad_gh_hookout) { ad_player_grapple5(); return; }
	if (!QI(E(G->self)->ad_gh_hookout))
	{
		qc::ad_player_grapple5();
		QCPP_LEAVE(); return;
	}
	// ad_GrappleHook_Distance();
	qc::ad_GrappleHook_Distance();
	// if (!self.ad_gh_onhook || self.ad_gh_hookdist < self.ad_hookent.ad_gh_minbeam) {
	if (!E(G->self)->ad_gh_onhook || E(G->self)->ad_gh_hookdist < E(E(G->self)->ad_hookent)->ad_gh_minbeam)
	{
		// ad_player_grapple3(); return;
		qc::ad_player_grapple3();
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:239
void ad_player_grapple5 ()
{
	QCPP_ENTERF(10656, 2);
	float t0;
	// void() ad_player_grapple5 = [$axattd4, ad_player_run] {
	QCPP_STATE(140.0f, G->ad_player_run);
	// if (!ad_frame_pause()) self.weaponframe=1;};
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507657, 1.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:245
void ad_player_sgreset ()
{
	QCPP_ENTERF(10657, 2);
	float t0;
	// void() ad_player_sgreset = [$shotatt1, ad_player_sg2] {
	QCPP_STATE(113.0f, G->ad_player_sg2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME;
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507664, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:249
void ad_player_sg1 ()
{
	QCPP_ENTERF(10658, 2);
	float t0;
	// void() ad_player_sg1 = [$shotatt1, ad_player_sg1] {
	QCPP_STATE(113.0f, G->ad_player_sg1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	QSETF(G->self, fld::weaponframe, 507672, 0.0f);
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// ad_W_FireShotgun ();
	qc::ad_W_FireShotgun();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:255
void ad_player_sg2 ()
{
	QCPP_ENTERF(10659, 2);
	float t0;
	// void() ad_player_sg2 =[$shotatt2, ad_player_sg3] { if (!ad_frame_pause()) self.weaponframe=2; };
	QCPP_STATE(114.0f, G->ad_player_sg3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507684, 2.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:256
void ad_player_sg3 ()
{
	QCPP_ENTERF(10660, 2);
	float t0;
	// void() ad_player_sg3 =[$shotatt3, ad_player_sg4] { if (!ad_frame_pause()) self.weaponframe=3; };
	QCPP_STATE(115.0f, G->ad_player_sg4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507691, 3.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:257
void ad_player_sg4 ()
{
	QCPP_ENTERF(10661, 2);
	float t0;
	// void() ad_player_sg4 =[$shotatt4, ad_player_sg5] { if (!ad_frame_pause()) self.weaponframe=4; };
	QCPP_STATE(116.0f, G->ad_player_sg5);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507698, 4.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:258
void ad_player_sg5 ()
{
	QCPP_ENTERF(10662, 2);
	float t0;
	// void() ad_player_sg5 =[$shotatt5, ad_player_sg1] { if (!ad_frame_pause()) self.weaponframe=5; };
	QCPP_STATE(117.0f, G->ad_player_sg1);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507705, 5.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:261
void ad_player_ssgreset ()
{
	QCPP_ENTERF(10663, 2);
	float t0;
	// void() ad_player_ssgreset =[$shotatt1, ad_player_supersg2] {
	QCPP_STATE(113.0f, G->ad_player_supersg2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME;
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507712, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:265
void ad_player_supersg1 ()
{
	QCPP_ENTERF(10664, 2);
	float t0;
	// void() ad_player_supersg1 =[$shotatt1, ad_player_supersg1] {
	QCPP_STATE(113.0f, G->ad_player_supersg1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	QSETF(G->self, fld::weaponframe, 507720, 0.0f);
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// ad_W_FireSuperShotgun ();
	qc::ad_W_FireSuperShotgun();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:271
void ad_player_supersg2 ()
{
	QCPP_ENTERF(10665, 2);
	float t0;
	// void() ad_player_supersg2 =[$shotatt2, ad_player_supersg3] { if (!ad_frame_pause()) self.weaponframe=2; };
	QCPP_STATE(114.0f, G->ad_player_supersg3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507732, 2.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:272
void ad_player_supersg3 ()
{
	QCPP_ENTERF(10666, 2);
	float t0;
	// void() ad_player_supersg3 =[$shotatt3, ad_player_supersg4] { if (!ad_frame_pause()) self.weaponframe=3; };
	QCPP_STATE(115.0f, G->ad_player_supersg4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507739, 3.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:273
void ad_player_supersg4 ()
{
	QCPP_ENTERF(10667, 2);
	float t0;
	// void() ad_player_supersg4 =[$shotatt4, ad_player_supersg5] { if (!ad_frame_pause()) self.weaponframe=4; };
	QCPP_STATE(116.0f, G->ad_player_supersg5);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507746, 4.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:274
void ad_player_supersg5 ()
{
	QCPP_ENTERF(10668, 2);
	float t0;
	// void() ad_player_supersg5 =[$shotatt5, ad_player_supersg6] { if (!ad_frame_pause()) self.weaponframe=5; };
	QCPP_STATE(117.0f, G->ad_player_supersg6);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507753, 5.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:275
void ad_player_supersg6 ()
{
	QCPP_ENTERF(10669, 2);
	float t0;
	// void() ad_player_supersg6 =[$shotatt6, ad_player_supersg1] {
	QCPP_STATE(118.0f, G->ad_player_supersg1);
	// if (!ad_frame_pause()) {
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		// self.weaponframe=6;
		QSETF(G->self, fld::weaponframe, 507760, 6.0f);
		// if (self.ammo_shells < 2) { ad_forceweaponswitch(0.2); return;}
		if (E(G->self)->ammo_shells < 2.0f)
		{
			qc::ad_forceweaponswitch(0.200000003f);
			QCPP_LEAVE(); return;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:286
void ad_nail_upd (float ad_oframe, float ad_ox)
{
	QCPP_ENTERF(10670, 1);
	float t0;
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// self.weaponframe = ad_oframe;
	QSETF(G->self, fld::weaponframe, 507777, ad_oframe);
	// ad_W_FireSpikes (0,ad_ox);
	qc::ad_W_FireSpikes(0.0f, ad_ox);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:293
void ad_player_nail1 ()
{
	QCPP_ENTERF(10671, 4);
	// void() ad_player_nail1 =[$nailatt1, ad_player_nail2] {ad_nail_upd(1,2);};
	QCPP_STATE(103.0f, G->ad_player_nail2);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(507786, 2, qct::ad_nail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:294
void ad_player_nail2 ()
{
	QCPP_ENTERF(10672, 4);
	// void() ad_player_nail2 =[$nailatt2, ad_player_nail3] {ad_nail_upd(2,-2);};
	QCPP_STATE(104.0f, G->ad_player_nail3);
	F(OFS_PARM0) = 2.0f;
	F(OFS_PARM1) = -2.0f;
	QCPP_CALL(507791, 2, qct::ad_nail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:295
void ad_player_nail3 ()
{
	QCPP_ENTERF(10673, 4);
	// void() ad_player_nail3 =[$nailatt1, ad_player_nail4] {ad_nail_upd(3,2);};
	QCPP_STATE(103.0f, G->ad_player_nail4);
	F(OFS_PARM0) = 3.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(507796, 2, qct::ad_nail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:296
void ad_player_nail4 ()
{
	QCPP_ENTERF(10674, 4);
	// void() ad_player_nail4 =[$nailatt2, ad_player_nail5] {ad_nail_upd(4,-2);};
	QCPP_STATE(104.0f, G->ad_player_nail5);
	F(OFS_PARM0) = 4.0f;
	F(OFS_PARM1) = -2.0f;
	QCPP_CALL(507801, 2, qct::ad_nail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:297
void ad_player_nail5 ()
{
	QCPP_ENTERF(10675, 4);
	// void() ad_player_nail5 =[$nailatt1, ad_player_nail6] {ad_nail_upd(5,2);};
	QCPP_STATE(103.0f, G->ad_player_nail6);
	F(OFS_PARM0) = 5.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(507806, 2, qct::ad_nail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:298
void ad_player_nail6 ()
{
	QCPP_ENTERF(10676, 4);
	// void() ad_player_nail6 =[$nailatt2, ad_player_nail7] {ad_nail_upd(6,-2);};
	QCPP_STATE(104.0f, G->ad_player_nail7);
	F(OFS_PARM0) = 6.0f;
	F(OFS_PARM1) = -2.0f;
	QCPP_CALL(507811, 2, qct::ad_nail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:299
void ad_player_nail7 ()
{
	QCPP_ENTERF(10677, 4);
	// void() ad_player_nail7 =[$nailatt1, ad_player_nail8] {ad_nail_upd(7,2);};
	QCPP_STATE(103.0f, G->ad_player_nail8);
	F(OFS_PARM0) = 7.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(507816, 2, qct::ad_nail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:300
void ad_player_nail8 ()
{
	QCPP_ENTERF(10678, 4);
	// void() ad_player_nail8 =[$nailatt2, ad_player_nail1] {ad_nail_upd(8,-2);};
	QCPP_STATE(104.0f, G->ad_player_nail1);
	F(OFS_PARM0) = 8.0f;
	F(OFS_PARM1) = -2.0f;
	QCPP_CALL(507821, 2, qct::ad_nail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:310
void ad_snail_upd (float ad_oframe, float ad_oz, float ad_ox)
{
	QCPP_ENTERF(10679, 1);
	float t0;
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// self.weaponframe = ad_oframe;
	QSETF(G->self, fld::weaponframe, 507831, ad_oframe);
	// ad_W_FireSpikes (ad_oz,ad_ox);
	qc::ad_W_FireSpikes(ad_oz, ad_ox);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:317
void ad_player_snail1 ()
{
	QCPP_ENTERF(10680, 5);
	// void() ad_player_snail1 =[$nailatt1, ad_player_snail2] {ad_snail_upd(1,8,2.5);};
	QCPP_STATE(103.0f, G->ad_player_snail2);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 8.0f;
	F(OFS_PARM2) = 2.5f;
	QCPP_CALL(507841, 3, qct::ad_snail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:318
void ad_player_snail2 ()
{
	QCPP_ENTERF(10681, 5);
	// void() ad_player_snail2 =[$nailatt2, ad_player_snail3] {ad_snail_upd(2,5.5,-3.5);};
	QCPP_STATE(104.0f, G->ad_player_snail3);
	F(OFS_PARM0) = 2.0f;
	F(OFS_PARM1) = 5.5f;
	F(OFS_PARM2) = -3.5f;
	QCPP_CALL(507847, 3, qct::ad_snail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:319
void ad_player_snail3 ()
{
	QCPP_ENTERF(10682, 5);
	// void() ad_player_snail3 =[$nailatt1, ad_player_snail4] {ad_snail_upd(3,3,2.5);};
	QCPP_STATE(103.0f, G->ad_player_snail4);
	F(OFS_PARM0) = 3.0f;
	F(OFS_PARM1) = 3.0f;
	F(OFS_PARM2) = 2.5f;
	QCPP_CALL(507853, 3, qct::ad_snail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:320
void ad_player_snail4 ()
{
	QCPP_ENTERF(10683, 5);
	// void() ad_player_snail4 =[$nailatt2, ad_player_snail5] {ad_snail_upd(4,9,0);};
	QCPP_STATE(104.0f, G->ad_player_snail5);
	F(OFS_PARM0) = 4.0f;
	F(OFS_PARM1) = 9.0f;
	F(OFS_PARM2) = 0.0f;
	QCPP_CALL(507859, 3, qct::ad_snail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:321
void ad_player_snail5 ()
{
	QCPP_ENTERF(10684, 5);
	// void() ad_player_snail5 =[$nailatt1, ad_player_snail6] {ad_snail_upd(5,3,-2.5);};
	QCPP_STATE(103.0f, G->ad_player_snail6);
	F(OFS_PARM0) = 5.0f;
	F(OFS_PARM1) = 3.0f;
	F(OFS_PARM2) = -2.5f;
	QCPP_CALL(507865, 3, qct::ad_snail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:322
void ad_player_snail6 ()
{
	QCPP_ENTERF(10685, 5);
	// void() ad_player_snail6 =[$nailatt2, ad_player_snail7] {ad_snail_upd(6,5.5,3.5);};
	QCPP_STATE(104.0f, G->ad_player_snail7);
	F(OFS_PARM0) = 6.0f;
	F(OFS_PARM1) = 5.5f;
	F(OFS_PARM2) = 3.5f;
	QCPP_CALL(507871, 3, qct::ad_snail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:323
void ad_player_snail7 ()
{
	QCPP_ENTERF(10686, 5);
	// void() ad_player_snail7 =[$nailatt1, ad_player_snail8] {ad_snail_upd(7,8,-2.5);};
	QCPP_STATE(103.0f, G->ad_player_snail8);
	F(OFS_PARM0) = 7.0f;
	F(OFS_PARM1) = 8.0f;
	F(OFS_PARM2) = -2.5f;
	QCPP_CALL(507877, 3, qct::ad_snail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:324
void ad_player_snail8 ()
{
	QCPP_ENTERF(10687, 5);
	// void() ad_player_snail8 =[$nailatt2, ad_player_snail1] {ad_snail_upd(8,2,0);};
	QCPP_STATE(104.0f, G->ad_player_snail1);
	F(OFS_PARM0) = 8.0f;
	F(OFS_PARM1) = 2.0f;
	F(OFS_PARM2) = 0.0f;
	QCPP_CALL(507883, 3, qct::ad_snail_upd);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:327
void ad_player_plasma1 ()
{
	QCPP_ENTERF(10688, 2);
	float t0;
	// void() ad_player_plasma1 =[$light1, ad_player_plasma2] {
	QCPP_STATE(105.0f, G->ad_player_plasma2);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// self.weaponframe = self.weaponframe + 1;
	QSETF(G->self, fld::weaponframe, 507896, E(G->self)->weaponframe + 1.0f);
	// if (self.weaponframe >= 5) self.weaponframe = ad_FIRE_WEAPON_FRAME;
	if (E(G->self)->weaponframe >= 5.0f)
	{
		QSETF(G->self, fld::weaponframe, 507901, G->TRUE_);
	}
	// ad_W_FirePlasma();
	qc::ad_W_FirePlasma();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:334
void ad_player_plasma2 ()
{
	QCPP_ENTERF(10689, 2);
	float t0;
	// void() ad_player_plasma2 =[$light2, ad_player_plasma1] {
	QCPP_STATE(106.0f, G->ad_player_plasma1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// self.weaponframe = self.weaponframe + 1;
	QSETF(G->self, fld::weaponframe, 507916, E(G->self)->weaponframe + 1.0f);
	// if (self.weaponframe >= 5) self.weaponframe = ad_FIRE_WEAPON_FRAME;
	if (E(G->self)->weaponframe >= 5.0f)
	{
		QSETF(G->self, fld::weaponframe, 507921, G->TRUE_);
	}
	// ad_W_FirePlasma();
	qc::ad_W_FirePlasma();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:343
void ad_player_light1 ()
{
	QCPP_ENTERF(10690, 2);
	float t0;
	// void() ad_player_light1 =[$light1, ad_player_light2] {
	QCPP_STATE(105.0f, G->ad_player_light2);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// self.weaponframe = self.weaponframe + 1;
	QSETF(G->self, fld::weaponframe, 507936, E(G->self)->weaponframe + 1.0f);
	// if (self.weaponframe >= 5) self.weaponframe = ad_FIRE_WEAPON_FRAME;
	if (E(G->self)->weaponframe >= 5.0f)
	{
		QSETF(G->self, fld::weaponframe, 507941, G->TRUE_);
	}
	// ad_W_FireLightning();
	qc::ad_W_FireLightning();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:350
void ad_player_light2 ()
{
	QCPP_ENTERF(10691, 2);
	float t0;
	// void() ad_player_light2 =[$light2, ad_player_light1] {
	QCPP_STATE(106.0f, G->ad_player_light1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// self.weaponframe = self.weaponframe + 1;
	QSETF(G->self, fld::weaponframe, 507956, E(G->self)->weaponframe + 1.0f);
	// if (self.weaponframe >= 5) self.weaponframe = ad_FIRE_WEAPON_FRAME;
	if (E(G->self)->weaponframe >= 5.0f)
	{
		QSETF(G->self, fld::weaponframe, 507961, G->TRUE_);
	}
	// ad_W_FireLightning();
	qc::ad_W_FireLightning();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:359
void ad_player_rockreset ()
{
	QCPP_ENTERF(10692, 2);
	float t0;
	// void() ad_player_rockreset =[$rockatt1, ad_player_rocket2] {
	QCPP_STATE(107.0f, G->ad_player_rocket2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME;
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507969, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:363
void ad_player_rocket1 ()
{
	QCPP_ENTERF(10693, 2);
	float t0;
	// void() ad_player_rocket1 =[$rockatt1, ad_player_rocket1] {
	QCPP_STATE(107.0f, G->ad_player_rocket1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	QSETF(G->self, fld::weaponframe, 507977, 0.0f);
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// ad_W_FireRocket();
	qc::ad_W_FireRocket();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:369
void ad_player_rocket2 ()
{
	QCPP_ENTERF(10694, 2);
	float t0;
	// void() ad_player_rocket2 =[$rockatt2, ad_player_rocket3] { if (!ad_frame_pause()) self.weaponframe=2;};
	QCPP_STATE(108.0f, G->ad_player_rocket3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507989, 2.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:370
void ad_player_rocket3 ()
{
	QCPP_ENTERF(10695, 2);
	float t0;
	// void() ad_player_rocket3 =[$rockatt3, ad_player_rocket4] { if (!ad_frame_pause()) self.weaponframe=3;};
	QCPP_STATE(109.0f, G->ad_player_rocket4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 507996, 3.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:371
void ad_player_rocket4 ()
{
	QCPP_ENTERF(10696, 2);
	float t0;
	// void() ad_player_rocket4 =[$rockatt4, ad_player_rocket5] { if (!ad_frame_pause()) self.weaponframe=4;};
	QCPP_STATE(110.0f, G->ad_player_rocket5);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 508003, 4.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:372
void ad_player_rocket5 ()
{
	QCPP_ENTERF(10697, 2);
	float t0;
	// void() ad_player_rocket5 =[$rockatt5, ad_player_rocket6] { if (!ad_frame_pause()) self.weaponframe=5;};
	QCPP_STATE(111.0f, G->ad_player_rocket6);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 508010, 5.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:373
void ad_player_rocket6 ()
{
	QCPP_ENTERF(10698, 2);
	float t0;
	// void() ad_player_rocket6 =[$rockatt6, ad_player_rocket1] { if (!ad_frame_pause()) self.weaponframe=6;};
	QCPP_STATE(112.0f, G->ad_player_rocket1);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 508017, 6.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:376
void ad_player_grenreset ()
{
	QCPP_ENTERF(10699, 2);
	float t0;
	// void() ad_player_grenreset =[$rockatt1, ad_player_grenade2] {
	QCPP_STATE(107.0f, G->ad_player_grenade2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME;
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 508024, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:380
void ad_player_grenade1 ()
{
	QCPP_ENTERF(10700, 2);
	float t0;
	// void() ad_player_grenade1 =[$rockatt1, ad_player_grenade1] {
	QCPP_STATE(107.0f, G->ad_player_grenade1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	QSETF(G->self, fld::weaponframe, 508032, 0.0f);
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		QCPP_LEAVE(); return;
	}
	// ad_W_FireGrenade();
	qc::ad_W_FireGrenade();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:386
void ad_player_grenade2 ()
{
	QCPP_ENTERF(10701, 2);
	float t0;
	// void() ad_player_grenade2 =[$rockatt2, ad_player_grenade3] { if (!ad_frame_pause()) self.weaponframe=2;};
	QCPP_STATE(108.0f, G->ad_player_grenade3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 508044, 2.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:387
void ad_player_grenade3 ()
{
	QCPP_ENTERF(10702, 2);
	float t0;
	// void() ad_player_grenade3 =[$rockatt3, ad_player_grenade4] { if (!ad_frame_pause()) self.weaponframe=3;};
	QCPP_STATE(109.0f, G->ad_player_grenade4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 508051, 3.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:388
void ad_player_grenade4 ()
{
	QCPP_ENTERF(10703, 2);
	float t0;
	// void() ad_player_grenade4 =[$rockatt4, ad_player_grenade5] { if (!ad_frame_pause()) self.weaponframe=4;};
	QCPP_STATE(110.0f, G->ad_player_grenade5);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 508058, 4.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:389
void ad_player_grenade5 ()
{
	QCPP_ENTERF(10704, 2);
	float t0;
	// void() ad_player_grenade5 =[$rockatt5, ad_player_grenade6] { if (!ad_frame_pause()) self.weaponframe=5;};
	QCPP_STATE(111.0f, G->ad_player_grenade6);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 508065, 5.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:390
void ad_player_grenade6 ()
{
	QCPP_ENTERF(10705, 2);
	float t0;
	// void() ad_player_grenade6 =[$rockatt6, ad_player_grenade1] { if (!ad_frame_pause()) self.weaponframe=6;};
	QCPP_STATE(112.0f, G->ad_player_grenade1);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		QSETF(G->self, fld::weaponframe, 508072, 6.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:397
void ad_death_bubble_spawn ()
{
	QCPP_ENTERF(10706, 4);
	int ad_bubble;
	// if (self.owner.waterlevel != 3) return;
	if (E(E(G->self)->owner)->waterlevel != 3.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_bubble = spawn();
	ad_bubble = QBUILTINI(qb::spawn);
	// ad_bubble.classname = "bubble";
	QSETI(ad_bubble, fld::classname, 508082, QSTR(56743, "bubble"));
	// ad_bubble.solid = ad_SOLID_NOT;
	QSETF(ad_bubble, fld::solid, 508084, 0.0f);
	// ad_bubble.movetype = ad_MOVETYPE_NOCLIP;
	QSETF(ad_bubble, fld::movetype, 508086, G->FL_CLIENT_);
	// setmodel (ad_bubble, ad_SBUBBLE_DROWN);
	QBUILTIN(qb::setmodel, ad_bubble, G->ad_SBUBBLE_DROWN);
	// ad_bubble.frame = ad_bubble.cnt = 0;
	QSETF(ad_bubble, fld::cnt, 508091, 0.0f);
	QSETF(ad_bubble, fld::frame, 508093, 0.0f);
	// setorigin (ad_bubble, self.owner.origin + '0 0 24');
	QBUILTIN(qb::setorigin, ad_bubble, E(E(G->self)->owner)->origin + glm::vec3(0.0f, 0.0f, 24.0f));
	// setsize (ad_bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, ad_bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// ad_bubble.velocity = '0 0 15';
	QSETV3(ad_bubble, fld::velocity, 508105, glm::vec3(0.0f, 0.0f, 15.0f));
	// ad_bubble.nextthink = time + 0.5;
	QSETF(ad_bubble, fld::nextthink, 508108, G->time + 0.5f);
	// ad_bubble.think = ad_misc_bubble_bob;
	QSETI(ad_bubble, fld::think, 508110, G->ad_misc_bubble_bob);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 508113, G->time + 0.100000001f);
	// self.think = ad_death_bubble_spawn;
	QSETI(G->self, fld::think, 508115, G->ad_death_bubble_spawn);
	// self.ad_air_finished = self.ad_air_finished + 1;
	QSETF(G->self, fld::ad_air_finished, 508119, E(G->self)->ad_air_finished + 1.0f);
	// if (self.ad_air_finished >= self.ad_bubble_count) remove(self);
	if (E(G->self)->ad_air_finished >= E(G->self)->ad_bubble_count)
	{
		QBUILTIN(qb::remove, G->self);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:422
void ad_death_bubbles (float ad_num_bubbles)
{
	QCPP_ENTERF(10707, 1);
	int ad_bubble_spawner;
	// ad_bubble_spawner = spawn();
	ad_bubble_spawner = QBUILTINI(qb::spawn);
	// ad_bubble_spawner.owner = self;
	QSETI(ad_bubble_spawner, fld::owner, 508130, G->self);
	// ad_bubble_spawner.ad_air_finished = 0;
	QSETF(ad_bubble_spawner, fld::ad_air_finished, 508132, 0.0f);
	// ad_bubble_spawner.ad_bubble_count = ad_num_bubbles;
	QSETF(ad_bubble_spawner, fld::ad_bubble_count, 508134, ad_num_bubbles);
	// setorigin (ad_bubble_spawner, self.origin);
	QBUILTIN(qb::setorigin, ad_bubble_spawner, E(G->self)->origin);
	// ad_bubble_spawner.nextthink = time + 0.1;
	QSETF(ad_bubble_spawner, fld::nextthink, 508140, G->time + 0.100000001f);
	// ad_bubble_spawner.think = ad_death_bubble_spawn;
	QSETI(ad_bubble_spawner, fld::think, 508142, G->ad_death_bubble_spawn);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:436
void ad_PainSound ()
{
	QCPP_ENTERF(10708, 3);
	float t0;
	int t1;
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_pain_finished > time) { self.ad_axhitme = 0; return; }
	if (E(G->self)->ad_pain_finished > G->time)
	{
		QSETF(G->self, fld::ad_axhitme, 508152, 0.0f);
		QCPP_LEAVE(); return;
	}
	// self.ad_pain_finished = time + 0.5;
	t1 = QCPP_ADDRESS(G->self, fld::ad_pain_finished, 508156);
	QCPP_STOREP(t1, QI(G->time + 0.5f));
	// if (ad_damage_attacker.classname == "teledeath") {
	if (QCPP_SEQ(E(G->ad_damage_attacker)->classname, QSTR(56628, "teledeath")))
	{
		// sound (self, ad_CHAN_VOICE, "player/teledth1.wav", 1, ad_ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.watertype == ad_CONTENT_WATER && self.waterlevel == 3) {
	t0 = E(G->self)->watertype == G->CONTENT_WATER_;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->waterlevel == 3.0f);
	}
	if (t0 && QF(t1))
	{
		// ad_death_bubbles(1);
		qc::ad_death_bubbles(1.0f);
		// if (random() > 0.5) sound (self, ad_CHAN_VOICE, "player/drown1.wav", 1, ad_ATTN_NORM);
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56801, "player/drown1.wav"), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, "player/drown2.wav", 1, ad_ATTN_NORM);
			goto s508290;
		}
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56802, "player/drown2.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.watertype == ad_CONTENT_SLIME) {
	if (E(G->self)->watertype == G->CONTENT_SLIME_)
	{
		// if (random() > 0.5) sound (self, ad_CHAN_VOICE, "player/lburn1.wav", 1, ad_ATTN_NORM);
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56803, "player/lburn1.wav"), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, "player/lburn2.wav", 1, ad_ATTN_NORM);
			goto s508290;
		}
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56804, "player/lburn2.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.watertype == ad_CONTENT_LAVA) {
	if (E(G->self)->watertype == G->CONTENT_LAVA_)
	{
		// if (random() > 0.5) sound (self, ad_CHAN_VOICE, "player/lburn1.wav", 1, ad_ATTN_NORM);
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56803, "player/lburn1.wav"), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, "player/lburn2.wav", 1, ad_ATTN_NORM);
			goto s508290;
		}
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56804, "player/lburn2.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_axhitme > 0) {
	if (E(G->self)->ad_axhitme > 0.0f)
	{
		// self.ad_axhitme = 0;
		QSETF(G->self, fld::ad_axhitme, 508237, 0.0f);
		// sound (self, ad_CHAN_VOICE, ad_SOUND_AXE_PLAYER, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_AXE_PLAYER, 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.lip = rint((random() * 5) + 1);
	t0 = qbi::random() * 5.0f;
	F(OFS_RETURN) = qbi::rint(t0 + 1.0f);
	QSETF(G->self, fld::lip, 508250, F(OFS_RETURN));
	// if (self.lip == 1) self.noise = "player/pain1.wav";
	switch (qcpp_case(E(G->self)->lip))
	{
	case 1:
		QSETI(G->self, fld::noise, 508255, QSTR(56805, "player/pain1.wav"));
		// else if (self.lip == 2) self.noise = "player/pain2.wav";
		break;
	case 2:
		QSETI(G->self, fld::noise, 508261, QSTR(56806, "player/pain2.wav"));
		// else if (self.lip == 3) self.noise = "player/pain3.wav";
		break;
	case 3:
		QSETI(G->self, fld::noise, 508267, QSTR(56807, "player/pain3.wav"));
		// else if (self.lip == 4) self.noise = "player/pain4.wav";
		break;
	case 4:
		QSETI(G->self, fld::noise, 508273, QSTR(56808, "player/pain4.wav"));
		// else if (self.lip == 5) self.noise = "player/pain5.wav";
		break;
	case 5:
		QSETI(G->self, fld::noise, 508279, QSTR(56809, "player/pain5.wav"));
		// else self.noise = "player/pain6.wav";
		break;
	default:
		QSETI(G->self, fld::noise, 508282, QSTR(56810, "player/pain6.wav"));
		// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
		break;
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// };
s508290:
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:484
void ad_player_pain1 ()
{
	QCPP_ENTERF(10709, 2);
	// void() ad_player_pain1 = [ $pain1, ad_player_pain2 ] {
	QCPP_STATE(35.0f, G->ad_player_pain2);
	// ad_PainSound();
	qc::ad_PainSound();
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	QSETF(G->self, fld::weaponframe, 508293, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:488
void ad_player_pain2 ()
{
	QCPP_ENTERF(10710, 2);
	// void() ad_player_pain2 = [ $pain2, ad_player_pain3 ] {};
	QCPP_STATE(36.0f, G->ad_player_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:489
void ad_player_pain3 ()
{
	QCPP_ENTERF(10711, 2);
	// void() ad_player_pain3 = [ $pain3, ad_player_pain4 ] {};
	QCPP_STATE(37.0f, G->ad_player_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:490
void ad_player_pain4 ()
{
	QCPP_ENTERF(10712, 2);
	// void() ad_player_pain4 = [ $pain4, ad_player_pain5 ] {};
	QCPP_STATE(38.0f, G->ad_player_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:491
void ad_player_pain5 ()
{
	QCPP_ENTERF(10713, 2);
	// void() ad_player_pain5 = [ $pain5, ad_player_pain6 ] {};
	QCPP_STATE(39.0f, G->ad_player_pain6);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:492
void ad_player_pain6 ()
{
	QCPP_ENTERF(10714, 2);
	// void() ad_player_pain6 = [ $pain6, ad_player_run ] {};
	QCPP_STATE(40.0f, G->ad_player_run);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:494
void ad_player_axpain1 ()
{
	QCPP_ENTERF(10715, 2);
	// void() ad_player_axpain1 = [ $axpain1, ad_player_axpain2 ] {
	QCPP_STATE(29.0f, G->ad_player_axpain2);
	// ad_PainSound();
	qc::ad_PainSound();
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	QSETF(G->self, fld::weaponframe, 508308, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:498
void ad_player_axpain2 ()
{
	QCPP_ENTERF(10716, 2);
	// void() ad_player_axpain2 = [ $axpain2, ad_player_axpain3 ] {};
	QCPP_STATE(30.0f, G->ad_player_axpain3);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:499
void ad_player_axpain3 ()
{
	QCPP_ENTERF(10717, 2);
	// void() ad_player_axpain3 = [ $axpain3, ad_player_axpain4 ] {};
	QCPP_STATE(31.0f, G->ad_player_axpain4);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:500
void ad_player_axpain4 ()
{
	QCPP_ENTERF(10718, 2);
	// void() ad_player_axpain4 = [ $axpain4, ad_player_axpain5 ] {};
	QCPP_STATE(32.0f, G->ad_player_axpain5);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:501
void ad_player_axpain5 ()
{
	QCPP_ENTERF(10719, 2);
	// void() ad_player_axpain5 = [ $axpain5, ad_player_axpain6 ] {};
	QCPP_STATE(33.0f, G->ad_player_axpain6);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:502
void ad_player_axpain6 ()
{
	QCPP_ENTERF(10720, 2);
	// void() ad_player_axpain6 = [ $axpain6, ad_player_run ] {};
	QCPP_STATE(34.0f, G->ad_player_run);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:506
void ad_player_pain (int, int, float)
{
	QCPP_ENTERF(10721, 3);
	// if (self.weaponframe) return;
	if (E(G->self)->weaponframe != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_invisible_finished > time) return;  // eyes don't have pain frames
	if (E(G->self)->ad_invisible_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.weapon == ad_IT_AXE) ad_player_axpain1 ();
	if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		qc::ad_player_axpain1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_player_pain1 ();
	qc::ad_player_pain1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:515
void ad_player_dead ()
{
	QCPP_ENTERF(10722, 5);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 508336, -1.0f);
	// self.deadflag = ad_DEAD_DEAD;
	QSETF(G->self, fld::deadflag, 508338, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:522
void ad_player_diea1 ()
{
	QCPP_ENTERF(10723, 2);
	// void() ad_player_diea1 = [ $deatha1, ad_player_diea2 ] {};
	QCPP_STATE(50.0f, G->ad_player_diea2);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:523
void ad_player_diea2 ()
{
	QCPP_ENTERF(10724, 2);
	// void() ad_player_diea2 = [ $deatha2, ad_player_diea3 ] {};
	QCPP_STATE(51.0f, G->ad_player_diea3);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:524
void ad_player_diea3 ()
{
	QCPP_ENTERF(10725, 2);
	// void() ad_player_diea3 = [ $deatha3, ad_player_diea4 ] {};
	QCPP_STATE(52.0f, G->ad_player_diea4);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:525
void ad_player_diea4 ()
{
	QCPP_ENTERF(10726, 2);
	// void() ad_player_diea4 = [ $deatha4, ad_player_diea5 ] {};
	QCPP_STATE(53.0f, G->ad_player_diea5);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:526
void ad_player_diea5 ()
{
	QCPP_ENTERF(10727, 2);
	// void() ad_player_diea5 = [ $deatha5, ad_player_diea6 ] {};
	QCPP_STATE(54.0f, G->ad_player_diea6);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:527
void ad_player_diea6 ()
{
	QCPP_ENTERF(10728, 2);
	// void() ad_player_diea6 = [ $deatha6, ad_player_diea7 ] {};
	QCPP_STATE(55.0f, G->ad_player_diea7);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:528
void ad_player_diea7 ()
{
	QCPP_ENTERF(10729, 2);
	// void() ad_player_diea7 = [ $deatha7, ad_player_diea8 ] {};
	QCPP_STATE(56.0f, G->ad_player_diea8);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:529
void ad_player_diea8 ()
{
	QCPP_ENTERF(10730, 2);
	// void() ad_player_diea8 = [ $deatha8, ad_player_diea9 ] {};
	QCPP_STATE(57.0f, G->ad_player_diea9);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:530
void ad_player_diea9 ()
{
	QCPP_ENTERF(10731, 2);
	// void() ad_player_diea9 = [ $deatha9, ad_player_diea10 ] {};
	QCPP_STATE(58.0f, G->ad_player_diea10);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:531
void ad_player_diea10 ()
{
	QCPP_ENTERF(10732, 2);
	// void() ad_player_diea10 = [ $deatha10, ad_player_diea11 ] {};
	QCPP_STATE(59.0f, G->ad_player_diea11);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:532
void ad_player_diea11 ()
{
	QCPP_ENTERF(10733, 2);
	// void() ad_player_diea11 = [ $deatha11, ad_player_diea11 ] {ad_player_dead();};
	QCPP_STATE(60.0f, G->ad_player_diea11);
	QCPP_CALL(508362, 0, qct::ad_player_dead);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:534
void ad_player_dieb1 ()
{
	QCPP_ENTERF(10734, 2);
	// void() ad_player_dieb1 = [ $deathb1, ad_player_dieb2 ] {};
	QCPP_STATE(61.0f, G->ad_player_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:535
void ad_player_dieb2 ()
{
	QCPP_ENTERF(10735, 2);
	// void() ad_player_dieb2 = [ $deathb2, ad_player_dieb3 ] {};
	QCPP_STATE(62.0f, G->ad_player_dieb3);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:536
void ad_player_dieb3 ()
{
	QCPP_ENTERF(10736, 2);
	// void() ad_player_dieb3 = [ $deathb3, ad_player_dieb4 ] {};
	QCPP_STATE(63.0f, G->ad_player_dieb4);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:537
void ad_player_dieb4 ()
{
	QCPP_ENTERF(10737, 2);
	// void() ad_player_dieb4 = [ $deathb4, ad_player_dieb5 ] {};
	QCPP_STATE(64.0f, G->ad_player_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:538
void ad_player_dieb5 ()
{
	QCPP_ENTERF(10738, 2);
	// void() ad_player_dieb5 = [ $deathb5, ad_player_dieb6 ] {};
	QCPP_STATE(65.0f, G->ad_player_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:539
void ad_player_dieb6 ()
{
	QCPP_ENTERF(10739, 2);
	// void() ad_player_dieb6 = [ $deathb6, ad_player_dieb7 ] {};
	QCPP_STATE(66.0f, G->ad_player_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:540
void ad_player_dieb7 ()
{
	QCPP_ENTERF(10740, 2);
	// void() ad_player_dieb7 = [ $deathb7, ad_player_dieb8 ] {};
	QCPP_STATE(67.0f, G->ad_player_dieb8);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:541
void ad_player_dieb8 ()
{
	QCPP_ENTERF(10741, 2);
	// void() ad_player_dieb8 = [ $deathb8, ad_player_dieb9 ] {};
	QCPP_STATE(68.0f, G->ad_player_dieb9);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:542
void ad_player_dieb9 ()
{
	QCPP_ENTERF(10742, 2);
	// void() ad_player_dieb9 = [ $deathb9, ad_player_dieb9 ] {ad_player_dead();};
	QCPP_STATE(69.0f, G->ad_player_dieb9);
	QCPP_CALL(508381, 0, qct::ad_player_dead);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:544
void ad_player_diec1 ()
{
	QCPP_ENTERF(10743, 2);
	// void() ad_player_diec1 = [ $deathc1, ad_player_diec2 ] {};
	QCPP_STATE(70.0f, G->ad_player_diec2);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:545
void ad_player_diec2 ()
{
	QCPP_ENTERF(10744, 2);
	// void() ad_player_diec2 = [ $deathc2, ad_player_diec3 ] {};
	QCPP_STATE(71.0f, G->ad_player_diec3);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:546
void ad_player_diec3 ()
{
	QCPP_ENTERF(10745, 2);
	// void() ad_player_diec3 = [ $deathc3, ad_player_diec4 ] {};
	QCPP_STATE(72.0f, G->ad_player_diec4);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:547
void ad_player_diec4 ()
{
	QCPP_ENTERF(10746, 2);
	// void() ad_player_diec4 = [ $deathc4, ad_player_diec5 ] {};
	QCPP_STATE(73.0f, G->ad_player_diec5);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:548
void ad_player_diec5 ()
{
	QCPP_ENTERF(10747, 2);
	// void() ad_player_diec5 = [ $deathc5, ad_player_diec6 ] {};
	QCPP_STATE(74.0f, G->ad_player_diec6);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:549
void ad_player_diec6 ()
{
	QCPP_ENTERF(10748, 2);
	// void() ad_player_diec6 = [ $deathc6, ad_player_diec7 ] {};
	QCPP_STATE(75.0f, G->ad_player_diec7);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:550
void ad_player_diec7 ()
{
	QCPP_ENTERF(10749, 2);
	// void() ad_player_diec7 = [ $deathc7, ad_player_diec8 ] {};
	QCPP_STATE(76.0f, G->ad_player_diec8);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:551
void ad_player_diec8 ()
{
	QCPP_ENTERF(10750, 2);
	// void() ad_player_diec8 = [ $deathc8, ad_player_diec9 ] {};
	QCPP_STATE(77.0f, G->ad_player_diec9);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:552
void ad_player_diec9 ()
{
	QCPP_ENTERF(10751, 2);
	// void() ad_player_diec9 = [ $deathc9, ad_player_diec10 ] {};
	QCPP_STATE(78.0f, G->ad_player_diec10);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:553
void ad_player_diec10 ()
{
	QCPP_ENTERF(10752, 2);
	// void() ad_player_diec10 = [ $deathc10, ad_player_diec11 ] {};
	QCPP_STATE(79.0f, G->ad_player_diec11);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:554
void ad_player_diec11 ()
{
	QCPP_ENTERF(10753, 2);
	// void() ad_player_diec11 = [ $deathc11, ad_player_diec12 ] {};
	QCPP_STATE(80.0f, G->ad_player_diec12);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:555
void ad_player_diec12 ()
{
	QCPP_ENTERF(10754, 2);
	// void() ad_player_diec12 = [ $deathc12, ad_player_diec13 ] {};
	QCPP_STATE(81.0f, G->ad_player_diec13);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:556
void ad_player_diec13 ()
{
	QCPP_ENTERF(10755, 2);
	// void() ad_player_diec13 = [ $deathc13, ad_player_diec14 ] {};
	QCPP_STATE(82.0f, G->ad_player_diec14);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:557
void ad_player_diec14 ()
{
	QCPP_ENTERF(10756, 2);
	// void() ad_player_diec14 = [ $deathc14, ad_player_diec15 ] {};
	QCPP_STATE(83.0f, G->ad_player_diec15);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:558
void ad_player_diec15 ()
{
	QCPP_ENTERF(10757, 2);
	// void() ad_player_diec15 = [ $deathc15, ad_player_diec15 ] {ad_player_dead();};
	QCPP_STATE(84.0f, G->ad_player_diec15);
	QCPP_CALL(508412, 0, qct::ad_player_dead);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:560
void ad_player_died1 ()
{
	QCPP_ENTERF(10758, 2);
	// void() ad_player_died1 = [ $deathd1, ad_player_died2 ] {};
	QCPP_STATE(85.0f, G->ad_player_died2);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:561
void ad_player_died2 ()
{
	QCPP_ENTERF(10759, 2);
	// void() ad_player_died2 = [ $deathd2, ad_player_died3 ] {};
	QCPP_STATE(86.0f, G->ad_player_died3);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:562
void ad_player_died3 ()
{
	QCPP_ENTERF(10760, 2);
	// void() ad_player_died3 = [ $deathd3, ad_player_died4 ] {};
	QCPP_STATE(87.0f, G->ad_player_died4);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:563
void ad_player_died4 ()
{
	QCPP_ENTERF(10761, 2);
	// void() ad_player_died4 = [ $deathd4, ad_player_died5 ] {};
	QCPP_STATE(88.0f, G->ad_player_died5);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:564
void ad_player_died5 ()
{
	QCPP_ENTERF(10762, 2);
	// void() ad_player_died5 = [ $deathd5, ad_player_died6 ] {};
	QCPP_STATE(89.0f, G->ad_player_died6);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:565
void ad_player_died6 ()
{
	QCPP_ENTERF(10763, 2);
	// void() ad_player_died6 = [ $deathd6, ad_player_died7 ] {};
	QCPP_STATE(90.0f, G->ad_player_died7);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:566
void ad_player_died7 ()
{
	QCPP_ENTERF(10764, 2);
	// void() ad_player_died7 = [ $deathd7, ad_player_died8 ] {};
	QCPP_STATE(91.0f, G->ad_player_died8);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:567
void ad_player_died8 ()
{
	QCPP_ENTERF(10765, 2);
	// void() ad_player_died8 = [ $deathd8, ad_player_died9 ] {};
	QCPP_STATE(92.0f, G->ad_player_died9);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:568
void ad_player_died9 ()
{
	QCPP_ENTERF(10766, 2);
	// void() ad_player_died9 = [ $deathd9, ad_player_died9 ] {ad_player_dead();};
	QCPP_STATE(93.0f, G->ad_player_died9);
	QCPP_CALL(508431, 0, qct::ad_player_dead);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:570
void ad_player_diee1 ()
{
	QCPP_ENTERF(10767, 2);
	// void() ad_player_diee1 = [ $deathe1, ad_player_diee2 ] {};
	QCPP_STATE(94.0f, G->ad_player_diee2);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:571
void ad_player_diee2 ()
{
	QCPP_ENTERF(10768, 2);
	// void() ad_player_diee2 = [ $deathe2, ad_player_diee3 ] {};
	QCPP_STATE(95.0f, G->ad_player_diee3);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:572
void ad_player_diee3 ()
{
	QCPP_ENTERF(10769, 2);
	// void() ad_player_diee3 = [ $deathe3, ad_player_diee4 ] {};
	QCPP_STATE(96.0f, G->ad_player_diee4);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:573
void ad_player_diee4 ()
{
	QCPP_ENTERF(10770, 2);
	// void() ad_player_diee4 = [ $deathe4, ad_player_diee5 ] {};
	QCPP_STATE(97.0f, G->ad_player_diee5);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:574
void ad_player_diee5 ()
{
	QCPP_ENTERF(10771, 2);
	// void() ad_player_diee5 = [ $deathe5, ad_player_diee6 ] {};
	QCPP_STATE(98.0f, G->ad_player_diee6);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:575
void ad_player_diee6 ()
{
	QCPP_ENTERF(10772, 2);
	// void() ad_player_diee6 = [ $deathe6, ad_player_diee7 ] {};
	QCPP_STATE(99.0f, G->ad_player_diee7);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:576
void ad_player_diee7 ()
{
	QCPP_ENTERF(10773, 2);
	// void() ad_player_diee7 = [ $deathe7, ad_player_diee8 ] {};
	QCPP_STATE(100.0f, G->ad_player_diee8);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:577
void ad_player_diee8 ()
{
	QCPP_ENTERF(10774, 2);
	// void() ad_player_diee8 = [ $deathe8, ad_player_diee9 ] {};
	QCPP_STATE(101.0f, G->ad_player_diee9);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:578
void ad_player_diee9 ()
{
	QCPP_ENTERF(10775, 2);
	// void() ad_player_diee9 = [ $deathe9, ad_player_diee9 ] {ad_player_dead();};
	QCPP_STATE(102.0f, G->ad_player_diee9);
	QCPP_CALL(508450, 0, qct::ad_player_dead);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:580
void ad_player_die_ax1 ()
{
	QCPP_ENTERF(10776, 2);
	// void() ad_player_die_ax1 = [ $axdeth1, ad_player_die_ax2 ] {};
	QCPP_STATE(41.0f, G->ad_player_die_ax2);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:581
void ad_player_die_ax2 ()
{
	QCPP_ENTERF(10777, 2);
	// void() ad_player_die_ax2 = [ $axdeth2, ad_player_die_ax3 ] {};
	QCPP_STATE(42.0f, G->ad_player_die_ax3);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:582
void ad_player_die_ax3 ()
{
	QCPP_ENTERF(10778, 2);
	// void() ad_player_die_ax3 = [ $axdeth3, ad_player_die_ax4 ] {};
	QCPP_STATE(43.0f, G->ad_player_die_ax4);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:583
void ad_player_die_ax4 ()
{
	QCPP_ENTERF(10779, 2);
	// void() ad_player_die_ax4 = [ $axdeth4, ad_player_die_ax5 ] {};
	QCPP_STATE(44.0f, G->ad_player_die_ax5);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:584
void ad_player_die_ax5 ()
{
	QCPP_ENTERF(10780, 2);
	// void() ad_player_die_ax5 = [ $axdeth5, ad_player_die_ax6 ] {};
	QCPP_STATE(45.0f, G->ad_player_die_ax6);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:585
void ad_player_die_ax6 ()
{
	QCPP_ENTERF(10781, 2);
	// void() ad_player_die_ax6 = [ $axdeth6, ad_player_die_ax7 ] {};
	QCPP_STATE(46.0f, G->ad_player_die_ax7);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:586
void ad_player_die_ax7 ()
{
	QCPP_ENTERF(10782, 2);
	// void() ad_player_die_ax7 = [ $axdeth7, ad_player_die_ax8 ] {};
	QCPP_STATE(47.0f, G->ad_player_die_ax8);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:587
void ad_player_die_ax8 ()
{
	QCPP_ENTERF(10783, 2);
	// void() ad_player_die_ax8 = [ $axdeth8, ad_player_die_ax9 ] {};
	QCPP_STATE(48.0f, G->ad_player_die_ax9);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:588
void ad_player_die_ax9 ()
{
	QCPP_ENTERF(10784, 2);
	// void() ad_player_die_ax9 = [ $axdeth9, ad_player_die_ax9 ] {ad_player_dead();};
	QCPP_STATE(49.0f, G->ad_player_die_ax9);
	QCPP_CALL(508469, 0, qct::ad_player_dead);
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:592
void ad_player_death_sound ()
{
	QCPP_ENTERF(10785, 3);
	float t0;
	// if (self.waterlevel == 3) {
	if (E(G->self)->waterlevel == 3.0f)
	{
		// ad_death_bubbles(20);
		qc::ad_death_bubbles(20.0f);
		// sound (self, ad_CHAN_VOICE, "player/h2odeath.wav", 1, ad_ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56814, "player/h2odeath.wav"), 1.0f, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// self.lip = rint ((random() * 4) + 1);
	t0 = qbi::random() * 4.0f;
	F(OFS_RETURN) = qbi::rint(t0 + 1.0f);
	QSETF(G->self, fld::lip, 508487, F(OFS_RETURN));
	// if (self.lip == 2) self.noise = "player/death2.wav";
	switch (qcpp_case(E(G->self)->lip))
	{
	case 2:
		QSETI(G->self, fld::noise, 508492, QSTR(56816, "player/death2.wav"));
		// else if (self.lip == 3) self.noise = "player/death3.wav";
		break;
	case 3:
		QSETI(G->self, fld::noise, 508498, QSTR(56817, "player/death3.wav"));
		// else if (self.lip == 4) self.noise = "player/death4.wav";
		break;
	case 4:
		QSETI(G->self, fld::noise, 508504, QSTR(56818, "player/death4.wav"));
		// else if (self.lip == 5) self.noise = "player/death5.wav";
		break;
	case 5:
		QSETI(G->self, fld::noise, 508510, QSTR(56819, "player/death5.wav"));
		// else self.noise = "player/death1.wav";
		break;
	default:
		QSETI(G->self, fld::noise, 508513, QSTR(56815, "player/death1.wav"));
		// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NONE);
		break;
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:612
void ad_player_gib ()
{
	QCPP_ENTERF(10786, 13);
	int t0;
	// self.ad_gibbed = ad_TRUE;
	QSETF(G->self, fld::ad_gibbed, 508522, G->TRUE_);
	// self.deadflag = ad_DEAD_DEAD;
	QSETF(G->self, fld::deadflag, 508524, G->VR_ATT_DAGGER_);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 508526, 0.0f);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 508528, -1.0f);
	// self.movetype = ad_MOVETYPE_BOUNCE;
	QSETF(G->self, fld::movetype, 508530, G->MOVETYPE_BOUNCE_);
	// setmodel (self, self.ad_headmdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->ad_headmdl));
	// setsize (self, '-16 -16 0', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// self.frame = 0;  // Reset frame, head model only has 1 frame
	QSETF(G->self, fld::frame, 508539, 0.0f);
	// self.height = 1; // Do not remove after model fadeout
	QSETF(G->self, fld::height, 508541, 1.0f);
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
	QSETV3(G->self, fld::avelocity, 508574, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.avelocity_y = 200 + random() * 200;
	t0 = QI(qbi::random() * 200.0f);
	QSETF(G->self, fld::avelocity_y, 508579, 200.0f + QF(t0));
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 508581, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.angles_y = self.ideal_yaw = random() * 360;
	t0 = QI(qbi::random() * 360.0f);
	QSETF(G->self, fld::ideal_yaw, 508585, QF(t0));
	QSETF(G->self, fld::angles_y, 508587, QF(t0));
	// if (ad_damage_attacker.classname == "teledeath")
	if (QCPP_SEQ(E(G->ad_damage_attacker)->classname, QSTR(56628, "teledeath")))
	{
		// sound (self, ad_CHAN_VOICE, "player/teledth1.wav", 1, ad_ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_damage_attacker.classname == "teledeath2")
	if (QCPP_SEQ(E(G->ad_damage_attacker)->classname, QSTR(56630, "teledeath2")))
	{
		// sound (self, ad_CHAN_VOICE, "player/teledth1.wav", 1, ad_ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, "player/gib.wav", 1, ad_ATTN_NONE);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56829, "player/gib.wav"), 1.0f, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound (self, ad_CHAN_VOICE, "player/udeath.wav", 1, ad_ATTN_NONE);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:657
void ad_player_death ()
{
	QCPP_ENTERF(10787, 3);
	float t0, t1;
	// if (self.health < -99) self.health = -99;
	if (E(G->self)->health < -99.0f)
	{
		QSETF(G->self, fld::health, 508629, -99.0f);
	}
	// if (deathmatch || coop) ad_DropBackpack();
	if (G->deathmatch || G->coop)
	{
		qc::ad_DropBackpack();
	}
	// ad_ResetPowerSystem(self,0,ad_TRUE);
	qc::ad_ResetPowerSystem(G->self, 0.0f, G->TRUE_);
	// ad_ResetDebuffSystem(self);
	qc::ad_ResetDebuffSystem(G->self);
	// self.weaponmodel="";
	QSETI(G->self, fld::weaponmodel, 508641, QSTR(53425, ""));
	// self.view_ofs = '0 0 8';
	QSETV3(G->self, fld::view_ofs, 508643, glm::vec3(0.0f, 0.0f, 8.0f));
	// self.deadflag = ad_DEAD_DYING;
	QSETF(G->self, fld::deadflag, 508645, G->TRUE_);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 508647, 0.0f);
	// self.movetype = ad_MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 508649, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 508655, t0);
	// setorigin(self, self.origin + '0 0 1');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 1.0f));
	// if (self.health < self.ad_gibhealth) ad_player_gib();
	if (E(G->self)->health < E(G->self)->ad_gibhealth)
	{
		qc::ad_player_gib();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_player_death_sound();
	qc::ad_player_death_sound();
	// self.angles_x = self.angles_z = 0;
	QSETF(G->self, fld::angles_z, 508669, 0.0f);
	QSETF(G->self, fld::angles, 508671, 0.0f);
	// if (self.velocity_z < 10)
	if (E(G->self)->velocity.z < 10.0f)
	{
		// self.velocity_z = self.velocity_z + random()*300;
		t0 = E(G->self)->velocity.z;
		t1 = qbi::random() * 300.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::velocity_z, 508680, t0);
	}
	// if (self.weapon == ad_IT_AXE) ad_player_die_ax1 ();
	if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		qc::ad_player_die_ax1();
		// };
		QCPP_LEAVE(); return;
	}
	// self.lip = 1 + floor(random()*6);
	t0 = 1.0f + qbi::floor(qbi::random() * 6.0f);
	QSETF(G->self, fld::lip, 508691, t0);
	// if (self.lip == 1) ad_player_diea1();
	if (E(G->self)->lip == 1.0f)
	{
		qc::ad_player_diea1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip == 2) ad_player_dieb1();
	if (E(G->self)->lip == 2.0f)
	{
		qc::ad_player_dieb1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip == 3) ad_player_diec1();
	if (E(G->self)->lip == 3.0f)
	{
		qc::ad_player_diec1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip == 4) ad_player_died1();
	if (E(G->self)->lip == 4.0f)
	{
		qc::ad_player_died1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_player_diee1();
	qc::ad_player_diee1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_player.qc:698
void ad_set_suicide_frame ()
{
	QCPP_ENTERF(10788, 3);
	// if (self.ad_gibbed == ad_TRUE) return; // already gibbed
	if (E(G->self)->ad_gibbed == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.frame = $deatha11;
	QSETF(G->self, fld::frame, 508719, 60.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 508721, 0.0f);
	// self.movetype = ad_MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 508723, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.deadflag = ad_DEAD_DEAD;
	QSETF(G->self, fld::deadflag, 508725, G->VR_ATT_DAGGER_);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 508727, -1.0f);
	// };
	QCPP_LEAVE(); return;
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
