// ad_mon_zombie.cpp -- the game code of QuakeC's ad/ad_mon_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_zombie.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_zombie.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int nextthink = 46;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_zombie_stand1 = 12807;
constexpr int ad_zombie_stand2 = 12808;
constexpr int ad_zombie_stand3 = 12809;
constexpr int ad_zombie_stand4 = 12810;
constexpr int ad_zombie_stand5 = 12811;
constexpr int ad_zombie_stand6 = 12812;
constexpr int ad_zombie_stand7 = 12813;
constexpr int ad_zombie_stand8 = 12814;
constexpr int ad_zombie_stand9 = 12815;
constexpr int ad_zombie_stand10 = 12816;
constexpr int ad_zombie_stand11 = 12817;
constexpr int ad_zombie_stand12 = 12818;
constexpr int ad_zombie_stand13 = 12819;
constexpr int ad_zombie_stand14 = 12820;
constexpr int ad_zombie_stand15 = 12821;
constexpr int ad_zombie_walk1 = 12822;
constexpr int ad_zombie_walk2 = 12823;
constexpr int ad_zombie_walk3 = 12824;
constexpr int ad_zombie_walk4 = 12825;
constexpr int ad_zombie_walk5 = 12826;
constexpr int ad_zombie_walk6 = 12827;
constexpr int ad_zombie_walk7 = 12828;
constexpr int ad_zombie_walk8 = 12829;
constexpr int ad_zombie_walk9 = 12830;
constexpr int ad_zombie_walk10 = 12831;
constexpr int ad_zombie_walk11 = 12832;
constexpr int ad_zombie_walk12 = 12833;
constexpr int ad_zombie_walk13 = 12834;
constexpr int ad_zombie_walk14 = 12835;
constexpr int ad_zombie_walk15 = 12836;
constexpr int ad_zombie_walk16 = 12837;
constexpr int ad_zombie_walk17 = 12838;
constexpr int ad_zombie_walk18 = 12839;
constexpr int ad_zombie_walk19 = 12840;
constexpr int ad_zombie_run1 = 12841;
constexpr int ad_zombie_run2 = 12842;
constexpr int ad_zombie_run3 = 12843;
constexpr int ad_zombie_run4 = 12844;
constexpr int ad_zombie_run5 = 12845;
constexpr int ad_zombie_run6 = 12846;
constexpr int ad_zombie_run7 = 12847;
constexpr int ad_zombie_run8 = 12848;
constexpr int ad_zombie_run9 = 12849;
constexpr int ad_zombie_run10 = 12850;
constexpr int ad_zombie_run11 = 12851;
constexpr int ad_zombie_run12 = 12852;
constexpr int ad_zombie_run13 = 12853;
constexpr int ad_zombie_run14 = 12854;
constexpr int ad_zombie_run15 = 12855;
constexpr int ad_zombie_run16 = 12856;
constexpr int ad_zombie_run17 = 12857;
constexpr int ad_zombie_run18 = 12858;
constexpr int ad_ZombieThrowFlesh = 12859;
constexpr int ad_zombie_atta1 = 12860;
constexpr int ad_zombie_atta2 = 12861;
constexpr int ad_zombie_atta3 = 12862;
constexpr int ad_zombie_atta4 = 12863;
constexpr int ad_zombie_atta5 = 12864;
constexpr int ad_zombie_atta6 = 12865;
constexpr int ad_zombie_atta7 = 12866;
constexpr int ad_zombie_atta8 = 12867;
constexpr int ad_zombie_atta9 = 12868;
constexpr int ad_zombie_atta10 = 12869;
constexpr int ad_zombie_atta11 = 12870;
constexpr int ad_zombie_atta12 = 12871;
constexpr int ad_zombie_atta13 = 12872;
constexpr int ad_zombie_attb1 = 12873;
constexpr int ad_zombie_attb2 = 12874;
constexpr int ad_zombie_attb3 = 12875;
constexpr int ad_zombie_attb4 = 12876;
constexpr int ad_zombie_attb5 = 12877;
constexpr int ad_zombie_attb6 = 12878;
constexpr int ad_zombie_attb7 = 12879;
constexpr int ad_zombie_attb8 = 12880;
constexpr int ad_zombie_attb9 = 12881;
constexpr int ad_zombie_attb10 = 12882;
constexpr int ad_zombie_attb11 = 12883;
constexpr int ad_zombie_attb12 = 12884;
constexpr int ad_zombie_attb13 = 12885;
constexpr int ad_zombie_attb14 = 12886;
constexpr int ad_zombie_attc1 = 12887;
constexpr int ad_zombie_attc2 = 12888;
constexpr int ad_zombie_attc3 = 12889;
constexpr int ad_zombie_attc4 = 12890;
constexpr int ad_zombie_attc5 = 12891;
constexpr int ad_zombie_attc6 = 12892;
constexpr int ad_zombie_attc7 = 12893;
constexpr int ad_zombie_attc8 = 12894;
constexpr int ad_zombie_attc9 = 12895;
constexpr int ad_zombie_attc10 = 12896;
constexpr int ad_zombie_attc11 = 12897;
constexpr int ad_zombie_attc12 = 12898;
constexpr int ad_zombie_missile = 12899;
constexpr int ad_zombie_paina1 = 12900;
constexpr int ad_zombie_paina2 = 12901;
constexpr int ad_zombie_paina3 = 12902;
constexpr int ad_zombie_paina4 = 12903;
constexpr int ad_zombie_paina5 = 12904;
constexpr int ad_zombie_paina6 = 12905;
constexpr int ad_zombie_paina7 = 12906;
constexpr int ad_zombie_paina8 = 12907;
constexpr int ad_zombie_paina9 = 12908;
constexpr int ad_zombie_paina10 = 12909;
constexpr int ad_zombie_paina11 = 12910;
constexpr int ad_zombie_paina12 = 12911;
constexpr int ad_zombie_painc1 = 12912;
constexpr int ad_zombie_painc2 = 12913;
constexpr int ad_zombie_painc3 = 12914;
constexpr int ad_zombie_painc4 = 12915;
constexpr int ad_zombie_painc5 = 12916;
constexpr int ad_zombie_painc6 = 12917;
constexpr int ad_zombie_painc7 = 12918;
constexpr int ad_zombie_painc8 = 12919;
constexpr int ad_zombie_painc9 = 12920;
constexpr int ad_zombie_painc10 = 12921;
constexpr int ad_zombie_painc11 = 12922;
constexpr int ad_zombie_painc12 = 12923;
constexpr int ad_zombie_painc13 = 12924;
constexpr int ad_zombie_painc14 = 12925;
constexpr int ad_zombie_painc15 = 12926;
constexpr int ad_zombie_painc16 = 12927;
constexpr int ad_zombie_painc17 = 12928;
constexpr int ad_zombie_painc18 = 12929;
constexpr int ad_zombie_paind1 = 12930;
constexpr int ad_zombie_paind2 = 12931;
constexpr int ad_zombie_paind3 = 12932;
constexpr int ad_zombie_paind4 = 12933;
constexpr int ad_zombie_paind5 = 12934;
constexpr int ad_zombie_paind6 = 12935;
constexpr int ad_zombie_paind7 = 12936;
constexpr int ad_zombie_paind8 = 12937;
constexpr int ad_zombie_paind9 = 12938;
constexpr int ad_zombie_paind10 = 12939;
constexpr int ad_zombie_paind11 = 12940;
constexpr int ad_zombie_paind12 = 12941;
constexpr int ad_zombie_paind13 = 12942;
constexpr int ad_zombie_painb1 = 12943;
constexpr int ad_zombie_painb2 = 12944;
constexpr int ad_zombie_painb3 = 12945;
constexpr int ad_zombie_painb4 = 12946;
constexpr int ad_zombie_painb5 = 12947;
constexpr int ad_zombie_painb6 = 12948;
constexpr int ad_zombie_painb7 = 12949;
constexpr int ad_zombie_painb8 = 12950;
constexpr int ad_zombie_painb9 = 12951;
constexpr int ad_zombie_painb10 = 12952;
constexpr int ad_zombie_painb11 = 12953;
constexpr int ad_zombie_painb12 = 12954;
constexpr int ad_zombie_painb13 = 12955;
constexpr int ad_zombie_painb14 = 12956;
constexpr int ad_zombie_painb15 = 12957;
constexpr int ad_zombie_painb16 = 12958;
constexpr int ad_zombie_painb17 = 12959;
constexpr int ad_zombie_painb18 = 12960;
constexpr int ad_zombie_painb19 = 12961;
constexpr int ad_zombie_painb20 = 12962;
constexpr int ad_zombie_painb21 = 12963;
constexpr int ad_zombie_painb22 = 12964;
constexpr int ad_zombie_painb23 = 12965;
constexpr int ad_zombie_painb24 = 12966;
constexpr int ad_zombie_painb25 = 12967;
constexpr int ad_zombie_painb26 = 12968;
constexpr int ad_zombie_painb27 = 12969;
constexpr int ad_zombie_painb28 = 12970;
constexpr int ad_zombie_paine1 = 12971;
constexpr int ad_zombie_paine2 = 12972;
constexpr int ad_zombie_paine3 = 12973;
constexpr int ad_zombie_paine4 = 12974;
constexpr int ad_zombie_paine5 = 12975;
constexpr int ad_zombie_paine6 = 12976;
constexpr int ad_zombie_paine7 = 12977;
constexpr int ad_zombie_paine8 = 12978;
constexpr int ad_zombie_paine9 = 12979;
constexpr int ad_zombie_paine10 = 12980;
constexpr int ad_zombie_paine11 = 12981;
constexpr int ad_zombie_paine12 = 12982;
constexpr int ad_zombie_paine13 = 12983;
constexpr int ad_zombie_paine14 = 12984;
constexpr int ad_zombie_paine15 = 12985;
constexpr int ad_zombie_paine16 = 12986;
constexpr int ad_zombie_paine17 = 12987;
constexpr int ad_zombie_paine18 = 12988;
constexpr int ad_zombie_paine19 = 12989;
constexpr int ad_zombie_paine20 = 12990;
constexpr int ad_zombie_paine21 = 12991;
constexpr int ad_zombie_paine22 = 12992;
constexpr int ad_zombie_paine23 = 12993;
constexpr int ad_zombie_paine24 = 12994;
constexpr int ad_zombie_paine25 = 12995;
constexpr int ad_zombie_paine26 = 12996;
constexpr int ad_zombie_paine27 = 12997;
constexpr int ad_zombie_paine28 = 12998;
constexpr int ad_zombie_paine29 = 12999;
constexpr int ad_zombie_paine30 = 13000;
constexpr int ad_zombie_pain = 13001;
constexpr int ad_zombie_wakeup = 13002;
constexpr int ad_zombie_onground = 13003;
constexpr int ad_zombie_sound = 13004;
constexpr int ad_zombie_die = 13005;
constexpr int ad_zombie_cruc1 = 13006;
constexpr int ad_zombie_cruc2 = 13007;
constexpr int ad_zombie_cruc3 = 13008;
constexpr int ad_zombie_cruc4 = 13009;
constexpr int ad_zombie_cruc5 = 13010;
constexpr int ad_zombie_cruc6 = 13011;
constexpr int ad_zombie_cruc_pain = 13012;
constexpr int ad_zombie_cruc_spawn = 13013;
constexpr int ad_zombie_cruc_setup = 13014;
constexpr int ad_monster_zombie = 13015;
constexpr int ad_monster_mummy = 13016;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_zombie.qc:56
void ad_zombie_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand1, 3);
	// void() ad_zombie_stand1 =[ $stand1,  ad_zombie_stand2 ] {
	QCPP_STATE(0.0f, G->ad_zombie_stand2);
	// ad_zombie_sound(2); self.solid = ad_SOLID_SLIDEBOX; ad_ai_stand();
	qc::ad_zombie_sound(2.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_stand();
	// };
}

// ad/ad_mon_zombie.qc:59
void ad_zombie_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand2, 2);
	// void() ad_zombie_stand2 =[ $stand2,  ad_zombie_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_zombie_stand3);
	QCPP_CALL(548720, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:60
void ad_zombie_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand3, 2);
	// void() ad_zombie_stand3 =[ $stand3,  ad_zombie_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_zombie_stand4);
	QCPP_CALL(548723, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:61
void ad_zombie_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand4, 2);
	// void() ad_zombie_stand4 =[ $stand4,  ad_zombie_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_zombie_stand5);
	QCPP_CALL(548726, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:62
void ad_zombie_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand5, 2);
	// void() ad_zombie_stand5 =[ $stand5,  ad_zombie_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_zombie_stand6);
	QCPP_CALL(548729, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:63
void ad_zombie_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand6, 2);
	// void() ad_zombie_stand6 =[ $stand6,  ad_zombie_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_zombie_stand7);
	QCPP_CALL(548732, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:64
void ad_zombie_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand7, 2);
	// void() ad_zombie_stand7 =[ $stand7,  ad_zombie_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_zombie_stand8);
	QCPP_CALL(548735, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:65
void ad_zombie_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand8, 2);
	// void() ad_zombie_stand8 =[ $stand8,  ad_zombie_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_zombie_stand9);
	QCPP_CALL(548738, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:66
void ad_zombie_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand9, 2);
	// void() ad_zombie_stand9 =[ $stand9,  ad_zombie_stand10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_zombie_stand10);
	QCPP_CALL(548741, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:67
void ad_zombie_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand10, 2);
	// void() ad_zombie_stand10 =[ $stand10,  ad_zombie_stand11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_zombie_stand11);
	QCPP_CALL(548744, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:68
void ad_zombie_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand11, 2);
	// void() ad_zombie_stand11 =[ $stand11,  ad_zombie_stand12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_zombie_stand12);
	QCPP_CALL(548747, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:69
void ad_zombie_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand12, 2);
	// void() ad_zombie_stand12 =[ $stand12,  ad_zombie_stand13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_zombie_stand13);
	QCPP_CALL(548750, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:70
void ad_zombie_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand13, 2);
	// void() ad_zombie_stand13 =[ $stand13,  ad_zombie_stand14 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_zombie_stand14);
	QCPP_CALL(548753, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:71
void ad_zombie_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand14, 2);
	// void() ad_zombie_stand14 =[ $stand14,  ad_zombie_stand15 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_zombie_stand15);
	QCPP_CALL(548756, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:72
void ad_zombie_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_stand15, 2);
	// void() ad_zombie_stand15 =[ $stand15,  ad_zombie_stand1 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_zombie_stand1);
	QCPP_CALL(548759, 0, qct::ad_ai_stand);
}

// ad/ad_mon_zombie.qc:75
void ad_zombie_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk1, 7);
	// void() ad_zombie_walk1  =[ $walk1,  ad_zombie_walk2 ] {
	QCPP_STATE(15.0f, G->ad_zombie_walk2);
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_walk(0);};
	game::self ().set (&qfields::ad_inpain, 0.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_walk(0.0f);
}

// ad/ad_mon_zombie.qc:77
void ad_zombie_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk2, 3);
	// void() ad_zombie_walk2  =[ $walk2,  ad_zombie_walk3 ] {ad_monster_footstep(ad_TRUE); ad_ai_walk(2);};
	QCPP_STATE(16.0f, G->ad_zombie_walk3);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(548771, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548773, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:78
void ad_zombie_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk3, 3);
	// void() ad_zombie_walk3  =[ $walk3,  ad_zombie_walk4 ] {ad_ai_walk(3);};
	QCPP_STATE(17.0f, G->ad_zombie_walk4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(548777, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:79
void ad_zombie_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk4, 3);
	// void() ad_zombie_walk4  =[ $walk4,  ad_zombie_walk5 ] {ad_ai_walk(2);};
	QCPP_STATE(18.0f, G->ad_zombie_walk5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548781, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:80
void ad_zombie_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk5, 3);
	// void() ad_zombie_walk5  =[ $walk5,  ad_zombie_walk6 ] {ad_ai_walk(1);};
	QCPP_STATE(19.0f, G->ad_zombie_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(548785, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:81
void ad_zombie_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk6, 3);
	// void() ad_zombie_walk6  =[ $walk6,  ad_zombie_walk7 ] {ad_ai_walk(0);};
	QCPP_STATE(20.0f, G->ad_zombie_walk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548789, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:82
void ad_zombie_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk7, 3);
	// void() ad_zombie_walk7  =[ $walk7,  ad_zombie_walk8 ] {ad_ai_walk(0);};
	QCPP_STATE(21.0f, G->ad_zombie_walk8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548793, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:83
void ad_zombie_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk8, 3);
	// void() ad_zombie_walk8  =[ $walk8,  ad_zombie_walk9 ] {ad_ai_walk(0);};
	QCPP_STATE(22.0f, G->ad_zombie_walk9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548797, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:84
void ad_zombie_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk9, 3);
	// void() ad_zombie_walk9  =[ $walk9,  ad_zombie_walk10 ] {ad_ai_walk(0);};
	QCPP_STATE(23.0f, G->ad_zombie_walk10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548801, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:85
void ad_zombie_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk10, 3);
	// void() ad_zombie_walk10 =[ $walk10, ad_zombie_walk11 ] {ad_ai_walk(0);};
	QCPP_STATE(24.0f, G->ad_zombie_walk11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548805, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:86
void ad_zombie_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk11, 3);
	// void() ad_zombie_walk11 =[ $walk11, ad_zombie_walk12 ] {ad_ai_walk(2);};
	QCPP_STATE(25.0f, G->ad_zombie_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548809, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:87
void ad_zombie_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk12, 3);
	// void() ad_zombie_walk12 =[ $walk12, ad_zombie_walk13 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(2);};
	QCPP_STATE(26.0f, G->ad_zombie_walk13);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(548813, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548815, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:88
void ad_zombie_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk13, 3);
	// void() ad_zombie_walk13 =[ $walk13, ad_zombie_walk14 ] {ad_ai_walk(1);};
	QCPP_STATE(27.0f, G->ad_zombie_walk14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(548819, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:89
void ad_zombie_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk14, 3);
	// void() ad_zombie_walk14 =[ $walk14, ad_zombie_walk15 ] {ad_ai_walk(0);};
	QCPP_STATE(28.0f, G->ad_zombie_walk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548823, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:90
void ad_zombie_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk15, 3);
	// void() ad_zombie_walk15 =[ $walk15, ad_zombie_walk16 ] {ad_ai_walk(0);};
	QCPP_STATE(29.0f, G->ad_zombie_walk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548827, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:91
void ad_zombie_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk16, 3);
	// void() ad_zombie_walk16 =[ $walk16, ad_zombie_walk17 ] {ad_ai_walk(0);};
	QCPP_STATE(30.0f, G->ad_zombie_walk17);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548831, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:92
void ad_zombie_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk17, 3);
	// void() ad_zombie_walk17 =[ $walk17, ad_zombie_walk18 ] {ad_ai_walk(0);};
	QCPP_STATE(31.0f, G->ad_zombie_walk18);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548835, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:93
void ad_zombie_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk18, 3);
	// void() ad_zombie_walk18 =[ $walk18, ad_zombie_walk19 ] {ad_ai_walk(0);};
	QCPP_STATE(32.0f, G->ad_zombie_walk19);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548839, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:94
void ad_zombie_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_walk19, 3);
	// void() ad_zombie_walk19 =[ $walk19, ad_zombie_walk1 ] {ad_zombie_sound(2);ad_ai_walk(0);};
	QCPP_STATE(33.0f, G->ad_zombie_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548843, 1, qct::ad_zombie_sound);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548845, 1, qct::ad_ai_walk);
}

// ad/ad_mon_zombie.qc:97
void ad_zombie_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run1, 7);
	// void() ad_zombie_run1  =[ $run1,  ad_zombie_run2 ] {
	QCPP_STATE(34.0f, G->ad_zombie_run2);
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_run(1);
	game::self ().set (&qfields::ad_inpain, 0.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_run(1.0f);
	// };
}

// ad/ad_mon_zombie.qc:100
void ad_zombie_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run2, 3);
	// void() ad_zombie_run2  =[ $run2,  ad_zombie_run3 ] {ad_ai_run(1);};
	QCPP_STATE(35.0f, G->ad_zombie_run3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(548857, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:101
void ad_zombie_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run3, 3);
	// void() ad_zombie_run3  =[ $run3,  ad_zombie_run4 ] {ad_ai_run(0);};
	QCPP_STATE(36.0f, G->ad_zombie_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548861, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:102
void ad_zombie_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run4, 3);
	// void() ad_zombie_run4  =[ $run4,  ad_zombie_run5 ] {ad_ai_run(1);};
	QCPP_STATE(37.0f, G->ad_zombie_run5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(548865, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:103
void ad_zombie_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run5, 3);
	// void() ad_zombie_run5  =[ $run5,  ad_zombie_run6 ] {ad_ai_run(2);};
	QCPP_STATE(38.0f, G->ad_zombie_run6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548869, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:104
void ad_zombie_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run6, 3);
	// void() ad_zombie_run6  =[ $run6,  ad_zombie_run7 ] {ad_ai_run(3);};
	QCPP_STATE(39.0f, G->ad_zombie_run7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(548873, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:105
void ad_zombie_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run7, 3);
	// void() ad_zombie_run7  =[ $run7,  ad_zombie_run8 ] {ad_ai_run(4);};
	QCPP_STATE(40.0f, G->ad_zombie_run8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(548877, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:106
void ad_zombie_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run8, 3);
	// void() ad_zombie_run8  =[ $run8,  ad_zombie_run9 ] {ad_ai_run(4);};
	QCPP_STATE(41.0f, G->ad_zombie_run9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(548881, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:107
void ad_zombie_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run9, 3);
	// void() ad_zombie_run9  =[ $run9,  ad_zombie_run10] {ad_monster_footstep(ad_FALSE); ad_ai_run(2);};
	QCPP_STATE(42.0f, G->ad_zombie_run10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(548885, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548887, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:108
void ad_zombie_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run10, 3);
	// void() ad_zombie_run10  =[ $run10,  ad_zombie_run11] {ad_ai_run(0);};
	QCPP_STATE(43.0f, G->ad_zombie_run11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548891, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:109
void ad_zombie_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run11, 3);
	// void() ad_zombie_run11  =[ $run11,  ad_zombie_run12] {ad_ai_run(0);};
	QCPP_STATE(44.0f, G->ad_zombie_run12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548895, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:110
void ad_zombie_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run12, 3);
	// void() ad_zombie_run12  =[ $run12,  ad_zombie_run13] {ad_ai_run(0);};
	QCPP_STATE(45.0f, G->ad_zombie_run13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548899, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:111
void ad_zombie_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run13, 3);
	// void() ad_zombie_run13  =[ $run13,  ad_zombie_run14] {ad_ai_run(2);};
	QCPP_STATE(46.0f, G->ad_zombie_run14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548903, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:112
void ad_zombie_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run14, 3);
	// void() ad_zombie_run14  =[ $run14,  ad_zombie_run15] {ad_ai_run(4);};
	QCPP_STATE(47.0f, G->ad_zombie_run15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(548907, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:113
void ad_zombie_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run15, 3);
	// void() ad_zombie_run15  =[ $run15,  ad_zombie_run16] {ad_ai_run(6);};
	QCPP_STATE(48.0f, G->ad_zombie_run16);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(548911, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:114
void ad_zombie_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run16, 3);
	// void() ad_zombie_run16  =[ $run16,  ad_zombie_run17] {ad_ai_run(7);};
	QCPP_STATE(49.0f, G->ad_zombie_run17);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(548915, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:115
void ad_zombie_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run17, 3);
	// void() ad_zombie_run17  =[ $run17,  ad_zombie_run18] {ad_monster_footstep(ad_FALSE); ad_ai_run(3);};
	QCPP_STATE(50.0f, G->ad_zombie_run18);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(548919, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(548921, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:116
void ad_zombie_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_run18, 3);
	// void() ad_zombie_run18  =[ $run18,  ad_zombie_run1 ] {ad_zombie_sound(3); ad_ai_run(8); };
	QCPP_STATE(51.0f, G->ad_zombie_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(548925, 1, qct::ad_zombie_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548927, 1, qct::ad_ai_run);
}

// ad/ad_mon_zombie.qc:122
void ad_ZombieThrowFlesh (glm::vec3 ad_st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ZombieThrowFlesh, 3);
	const Ent self = game::self ();
	float t2;
	glm::vec3 ad_org, ad_dir, ad_ang, ad_avel, v0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_st);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_st);
	// if ( ad_query_configflag(ad_SVR_ZAWARE) || self.ad_no_zaware ) {
	t2 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	if (t2 || self->ad_no_zaware)
	{
		// ad_dir = normalize(self.enemy.origin - ad_org);
		ad_dir = qbi::normalize(E(self->enemy)->origin - ad_org);
		// ad_dir = ad_dir * ad_SPEED_ZOMBFLESH;
		ad_dir = ad_dir * G->ad_CT_REFLECTLIGHT;
		// ad_dir_z = ad_ELEV_ZAXIS;
		ad_dir.z = G->MAX_CHARMER_DISTANCE_;
		// else {
		// self.ad_attack_speed = ad_SPEED_ZOMBFLESH + (ad_skill * ad_SPEED_ZOMBIESKILL);
	}
	else
	{
		self.set (&qfields::ad_attack_speed, G->ad_CT_REFLECTLIGHT + (G->ad_skill * G->IID_ROCKETS_));
		// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, ad_org, self.enemy.origin, self.ad_attack_speed);
		F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, ad_org, E(self->enemy)->origin, self->ad_attack_speed);
		self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
		// ad_ang = vectoangles(self.enemy.origin - ad_org);
		ad_ang = QBUILTINV(qb::vectoangles, E(self->enemy)->origin - ad_org);
		// ad_ang_x = -self.ad_attack_elev;
		ad_ang.x = 0.0f - self->ad_attack_elev;
		// makevectors (ad_ang);
		QBUILTIN(qb::makevectors, ad_ang);
		// ad_dir = v_forward * self.ad_attack_speed;
		ad_dir = G->v_forward * self->ad_attack_speed;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
	}
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_FLESH);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_FLESH);
	// };
}

// ad/ad_mon_zombie.qc:152
void ad_zombie_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta1, 2);
	// void() ad_zombie_atta1  =[ $atta1,  ad_zombie_atta2 ] {ad_ai_face();};
	QCPP_STATE(52.0f, G->ad_zombie_atta2);
	QCPP_CALL(548989, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:153
void ad_zombie_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta2, 2);
	// void() ad_zombie_atta2  =[ $atta2,  ad_zombie_atta3 ] {ad_ai_face();};
	QCPP_STATE(53.0f, G->ad_zombie_atta3);
	QCPP_CALL(548992, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:154
void ad_zombie_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta3, 2);
	// void() ad_zombie_atta3  =[ $atta3,  ad_zombie_atta4 ] {ad_ai_face();};
	QCPP_STATE(54.0f, G->ad_zombie_atta4);
	QCPP_CALL(548995, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:155
void ad_zombie_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta4, 2);
	// void() ad_zombie_atta4  =[ $atta4,  ad_zombie_atta5 ] {ad_ai_face();};
	QCPP_STATE(55.0f, G->ad_zombie_atta5);
	QCPP_CALL(548998, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:156
void ad_zombie_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta5, 2);
	// void() ad_zombie_atta5  =[ $atta5,  ad_zombie_atta6 ] {ad_ai_face();};
	QCPP_STATE(56.0f, G->ad_zombie_atta6);
	QCPP_CALL(549001, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:157
void ad_zombie_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta6, 2);
	// void() ad_zombie_atta6  =[ $atta6,  ad_zombie_atta7 ] {ad_ai_face();};
	QCPP_STATE(57.0f, G->ad_zombie_atta7);
	QCPP_CALL(549004, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:158
void ad_zombie_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta7, 2);
	// void() ad_zombie_atta7  =[ $atta7,  ad_zombie_atta8 ] {ad_ai_face();};
	QCPP_STATE(58.0f, G->ad_zombie_atta8);
	QCPP_CALL(549007, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:159
void ad_zombie_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta8, 2);
	// void() ad_zombie_atta8  =[ $atta8,  ad_zombie_atta9 ] {ad_ai_face();};
	QCPP_STATE(59.0f, G->ad_zombie_atta9);
	QCPP_CALL(549010, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:160
void ad_zombie_atta9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta9, 2);
	// void() ad_zombie_atta9  =[ $atta9,  ad_zombie_atta10 ] {ad_ai_face();};
	QCPP_STATE(60.0f, G->ad_zombie_atta10);
	QCPP_CALL(549013, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:161
void ad_zombie_atta10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta10, 2);
	const Ent self = game::self ();
	// void() ad_zombie_atta10 =[ $atta10, ad_zombie_atta11 ] {ad_ai_face();
	QCPP_STATE(61.0f, G->ad_zombie_atta11);
	qc::ad_ai_face();
	// self.ad_attack_speed = ad_SPEED_ZOMBFLESH + (ad_skill * ad_SPEED_ZOMBIESKILL);
	self.set (&qfields::ad_attack_speed, G->ad_CT_REFLECTLIGHT + (G->ad_skill * G->IID_ROCKETS_));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_zombie.qc:164
void ad_zombie_atta11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta11, 2);
	const Ent self = game::self ();
	// void() ad_zombie_atta11 =[ $atta11, ad_zombie_atta12 ] {ad_ai_face();
	QCPP_STATE(62.0f, G->ad_zombie_atta12);
	qc::ad_ai_face();
	// self.ad_attack_speed = ad_SPEED_ZOMBFLESH + (ad_skill * ad_SPEED_ZOMBIESKILL);
	self.set (&qfields::ad_attack_speed, G->ad_CT_REFLECTLIGHT + (G->ad_skill * G->IID_ROCKETS_));
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_zombie.qc:167
void ad_zombie_atta12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta12, 4);
	bool t0;
	// void() ad_zombie_atta12 =[ $atta12, ad_zombie_atta13 ] {
	QCPP_STATE(63.0f, G->ad_zombie_atta13);
	// if (VR_AimCone_Wait(ad_zombie_atta12, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_zombie_atta12.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_ZombieThrowFlesh('8 12 28');};
	qc::ad_ZombieThrowFlesh(glm::vec3(8.0f, 12.0f, 28.0f));
}

// ad/ad_mon_zombie.qc:171
void ad_zombie_atta13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_atta13, 2);
	// void() ad_zombie_atta13 =[ $atta13, ad_zombie_run1 ] {};
	QCPP_STATE(64.0f, G->ad_zombie_run1);
}

// ad/ad_mon_zombie.qc:174
void ad_zombie_attb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb1, 2);
	// void() ad_zombie_attb1  =[ $attb1,  ad_zombie_attb2 ] {ad_ai_face();};
	QCPP_STATE(65.0f, G->ad_zombie_attb2);
	QCPP_CALL(549059, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:175
void ad_zombie_attb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb2, 2);
	// void() ad_zombie_attb2  =[ $attb2,  ad_zombie_attb3 ] {ad_ai_face();};
	QCPP_STATE(66.0f, G->ad_zombie_attb3);
	QCPP_CALL(549062, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:176
void ad_zombie_attb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb3, 2);
	// void() ad_zombie_attb3  =[ $attb3,  ad_zombie_attb4 ] {ad_ai_face();};
	QCPP_STATE(67.0f, G->ad_zombie_attb4);
	QCPP_CALL(549065, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:177
void ad_zombie_attb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb4, 2);
	// void() ad_zombie_attb4  =[ $attb4,  ad_zombie_attb5 ] {ad_ai_face();};
	QCPP_STATE(68.0f, G->ad_zombie_attb5);
	QCPP_CALL(549068, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:178
void ad_zombie_attb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb5, 2);
	// void() ad_zombie_attb5  =[ $attb5,  ad_zombie_attb6 ] {ad_ai_face();};
	QCPP_STATE(69.0f, G->ad_zombie_attb6);
	QCPP_CALL(549071, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:179
void ad_zombie_attb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb6, 2);
	// void() ad_zombie_attb6  =[ $attb6,  ad_zombie_attb7 ] {ad_ai_face();};
	QCPP_STATE(70.0f, G->ad_zombie_attb7);
	QCPP_CALL(549074, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:180
void ad_zombie_attb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb7, 2);
	// void() ad_zombie_attb7  =[ $attb7,  ad_zombie_attb8 ] {ad_ai_face();};
	QCPP_STATE(71.0f, G->ad_zombie_attb8);
	QCPP_CALL(549077, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:181
void ad_zombie_attb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb8, 2);
	// void() ad_zombie_attb8  =[ $attb8,  ad_zombie_attb9 ] {ad_ai_face();};
	QCPP_STATE(72.0f, G->ad_zombie_attb9);
	QCPP_CALL(549080, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:182
void ad_zombie_attb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb9, 2);
	// void() ad_zombie_attb9  =[ $attb9,  ad_zombie_attb10 ] {ad_ai_face();};
	QCPP_STATE(73.0f, G->ad_zombie_attb10);
	QCPP_CALL(549083, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:183
void ad_zombie_attb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb10, 2);
	// void() ad_zombie_attb10 =[ $attb10, ad_zombie_attb11 ] {ad_ai_face();};
	QCPP_STATE(74.0f, G->ad_zombie_attb11);
	QCPP_CALL(549086, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:184
void ad_zombie_attb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb11, 2);
	const Ent self = game::self ();
	// void() ad_zombie_attb11 =[ $attb11, ad_zombie_attb12 ] {ad_ai_face();
	QCPP_STATE(75.0f, G->ad_zombie_attb12);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, E(self->enemy)->origin, G->ad_CT_REFLECTLIGHT);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_zombie.qc:186
void ad_zombie_attb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb12, 2);
	const Ent self = game::self ();
	// void() ad_zombie_attb12 =[ $attb12, ad_zombie_attb13 ] {ad_ai_face();
	QCPP_STATE(76.0f, G->ad_zombie_attb13);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, G->ad_CT_REFLECTLIGHT);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_zombie.qc:188
void ad_zombie_attb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb13, 4);
	bool t0;
	// void() ad_zombie_attb13 =[ $attb13, ad_zombie_attb14 ] {
	QCPP_STATE(77.0f, G->ad_zombie_attb14);
	// if (VR_AimCone_Wait(ad_zombie_attb13, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_zombie_attb13.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_ZombieThrowFlesh('6 -6 26');};
	qc::ad_ZombieThrowFlesh(glm::vec3(6.0f, -6.0f, 26.0f));
}

// ad/ad_mon_zombie.qc:192
void ad_zombie_attb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attb14, 2);
	// void() ad_zombie_attb14 =[ $attb13, ad_zombie_run1 ] {};
	QCPP_STATE(77.0f, G->ad_zombie_run1);
}

// ad/ad_mon_zombie.qc:195
void ad_zombie_attc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc1, 2);
	// void() ad_zombie_attc1  =[ $attc1,  ad_zombie_attc2 ] {ad_ai_face();};
	QCPP_STATE(79.0f, G->ad_zombie_attc2);
	QCPP_CALL(549124, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:196
void ad_zombie_attc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc2, 2);
	// void() ad_zombie_attc2  =[ $attc2,  ad_zombie_attc3 ] {ad_ai_face();};
	QCPP_STATE(80.0f, G->ad_zombie_attc3);
	QCPP_CALL(549127, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:197
void ad_zombie_attc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc3, 2);
	// void() ad_zombie_attc3  =[ $attc3,  ad_zombie_attc4 ] {ad_ai_face();};
	QCPP_STATE(81.0f, G->ad_zombie_attc4);
	QCPP_CALL(549130, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:198
void ad_zombie_attc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc4, 2);
	// void() ad_zombie_attc4  =[ $attc4,  ad_zombie_attc5 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_zombie_attc5);
	QCPP_CALL(549133, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:199
void ad_zombie_attc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc5, 2);
	// void() ad_zombie_attc5  =[ $attc5,  ad_zombie_attc6 ] {ad_ai_face();};
	QCPP_STATE(83.0f, G->ad_zombie_attc6);
	QCPP_CALL(549136, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:200
void ad_zombie_attc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc6, 2);
	// void() ad_zombie_attc6  =[ $attc6,  ad_zombie_attc7 ] {ad_ai_face();};
	QCPP_STATE(84.0f, G->ad_zombie_attc7);
	QCPP_CALL(549139, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:201
void ad_zombie_attc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc7, 2);
	// void() ad_zombie_attc7  =[ $attc7,  ad_zombie_attc8 ] {ad_ai_face();};
	QCPP_STATE(85.0f, G->ad_zombie_attc8);
	QCPP_CALL(549142, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:202
void ad_zombie_attc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc8, 2);
	// void() ad_zombie_attc8  =[ $attc8,  ad_zombie_attc9 ] {ad_ai_face();};
	QCPP_STATE(86.0f, G->ad_zombie_attc9);
	QCPP_CALL(549145, 0, qct::ad_ai_face);
}

// ad/ad_mon_zombie.qc:203
void ad_zombie_attc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc9, 2);
	const Ent self = game::self ();
	// void() ad_zombie_attc9  =[ $attc9,  ad_zombie_attc10 ] {ad_ai_face();
	QCPP_STATE(87.0f, G->ad_zombie_attc10);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, E(self->enemy)->origin, G->ad_CT_REFLECTLIGHT);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_zombie.qc:205
void ad_zombie_attc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc10, 2);
	const Ent self = game::self ();
	// void() ad_zombie_attc10 =[ $attc10, ad_zombie_attc11 ] {ad_ai_face();
	QCPP_STATE(88.0f, G->ad_zombie_attc11);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, G->ad_CT_REFLECTLIGHT);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_zombie.qc:207
void ad_zombie_attc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc11, 4);
	bool t0;
	// void() ad_zombie_attc11 =[ $attc11, ad_zombie_attc12 ] {
	QCPP_STATE(89.0f, G->ad_zombie_attc12);
	// if (VR_AimCone_Wait(ad_zombie_attc11, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_zombie_attc11.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_ZombieThrowFlesh('18 13 24');};
	qc::ad_ZombieThrowFlesh(glm::vec3(18.0f, 13.0f, 24.0f));
}

// ad/ad_mon_zombie.qc:211
void ad_zombie_attc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_attc12, 2);
	// void() ad_zombie_attc12 =[ $attc12, ad_zombie_run1  ] {};
	QCPP_STATE(90.0f, G->ad_zombie_run1);
}

// ad/ad_mon_zombie.qc:215
void ad_zombie_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_missile, 3);
	const Ent self = game::self ();
	// self.lip = self.ad_meleeattack;
	self.set (&qfields::lip, self->ad_meleeattack);
	// while (self.lip == self.ad_meleeattack) {
	for (;;)
	{
		frame.loop (4);
		if (!(self->lip == self->ad_meleeattack)) break;
		// self.lip = rint(random()*3);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
		self.set (&qfields::lip, F(OFS_RETURN));
	}
	// }
	// self.ad_meleeattack = self.lip;
	self.set (&qfields::ad_meleeattack, self->lip);
	// if (self.ad_meleeattack == 1) ad_zombie_atta1 ();
	if (self->ad_meleeattack == 1.0f)
	{
		qc::ad_zombie_atta1();
		// };
		return;
	}
	// else if (self.ad_meleeattack == 2) ad_zombie_attb1 ();
	if (self->ad_meleeattack == 2.0f)
	{
		qc::ad_zombie_attb1();
		// };
		return;
	}
	// else ad_zombie_attc1 ();
	qc::ad_zombie_attc1();
	// };
}

// ad/ad_mon_zombie.qc:231
void ad_zombie_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina1, 3);
	// void() ad_zombie_paina1 =[ $paina1, ad_zombie_paina2 ] {ad_zombie_sound(4);};
	QCPP_STATE(91.0f, G->ad_zombie_paina2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(549212, 1, qct::ad_zombie_sound);
}

// ad/ad_mon_zombie.qc:232
void ad_zombie_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina2, 3);
	// void() ad_zombie_paina2 =[ $paina2, ad_zombie_paina3 ] {ad_ai_painforward(3);};
	QCPP_STATE(92.0f, G->ad_zombie_paina3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549216, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_zombie.qc:233
void ad_zombie_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina3, 3);
	// void() ad_zombie_paina3 =[ $paina3, ad_zombie_paina4 ] {ad_ai_painforward(1);};
	QCPP_STATE(93.0f, G->ad_zombie_paina4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549220, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_zombie.qc:234
void ad_zombie_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina4, 3);
	// void() ad_zombie_paina4 =[ $paina4, ad_zombie_paina5 ] {ad_ai_pain(1);};
	QCPP_STATE(94.0f, G->ad_zombie_paina5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549224, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:235
void ad_zombie_paina5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina5, 3);
	// void() ad_zombie_paina5 =[ $paina5, ad_zombie_paina6 ] {ad_ai_pain(3);};
	QCPP_STATE(95.0f, G->ad_zombie_paina6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549228, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:236
void ad_zombie_paina6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina6, 3);
	// void() ad_zombie_paina6 =[ $paina6, ad_zombie_paina7 ] {ad_ai_pain(1);};
	QCPP_STATE(96.0f, G->ad_zombie_paina7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549232, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:237
void ad_zombie_paina7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina7, 2);
	// void() ad_zombie_paina7 =[ $paina7, ad_zombie_paina8 ] {};
	QCPP_STATE(97.0f, G->ad_zombie_paina8);
}

// ad/ad_mon_zombie.qc:238
void ad_zombie_paina8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina8, 2);
	// void() ad_zombie_paina8 =[ $paina8, ad_zombie_paina9 ] {};
	QCPP_STATE(98.0f, G->ad_zombie_paina9);
}

// ad/ad_mon_zombie.qc:239
void ad_zombie_paina9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina9, 2);
	// void() ad_zombie_paina9 =[ $paina9, ad_zombie_paina10 ] {};
	QCPP_STATE(99.0f, G->ad_zombie_paina10);
}

// ad/ad_mon_zombie.qc:240
void ad_zombie_paina10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina10, 2);
	// void() ad_zombie_paina10 =[ $paina10, ad_zombie_paina11 ] {};
	QCPP_STATE(100.0f, G->ad_zombie_paina11);
}

// ad/ad_mon_zombie.qc:241
void ad_zombie_paina11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina11, 2);
	// void() ad_zombie_paina11 =[ $paina11, ad_zombie_paina12 ] {};
	QCPP_STATE(101.0f, G->ad_zombie_paina12);
}

// ad/ad_mon_zombie.qc:242
void ad_zombie_paina12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paina12, 2);
	// void() ad_zombie_paina12 =[ $paina12, ad_zombie_run1  ] {};
	QCPP_STATE(102.0f, G->ad_zombie_run1);
}

// ad/ad_mon_zombie.qc:245
void ad_zombie_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc1, 3);
	// void() ad_zombie_painc1 =[ $painc1, ad_zombie_painc2 ] {ad_zombie_sound(4);};
	QCPP_STATE(131.0f, G->ad_zombie_painc2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(549248, 1, qct::ad_zombie_sound);
}

// ad/ad_mon_zombie.qc:246
void ad_zombie_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc2, 2);
	// void() ad_zombie_painc2 =[ $painc2, ad_zombie_painc3 ] {};
	QCPP_STATE(132.0f, G->ad_zombie_painc3);
}

// ad/ad_mon_zombie.qc:247
void ad_zombie_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc3, 3);
	// void() ad_zombie_painc3 =[ $painc3, ad_zombie_painc4 ] {ad_ai_pain(3);};
	QCPP_STATE(133.0f, G->ad_zombie_painc4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549254, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:248
void ad_zombie_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc4, 3);
	// void() ad_zombie_painc4 =[ $painc4, ad_zombie_painc5 ] {ad_ai_pain(1);};
	QCPP_STATE(134.0f, G->ad_zombie_painc5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549258, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:249
void ad_zombie_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc5, 2);
	// void() ad_zombie_painc5 =[ $painc5, ad_zombie_painc6 ] {};
	QCPP_STATE(135.0f, G->ad_zombie_painc6);
}

// ad/ad_mon_zombie.qc:250
void ad_zombie_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc6, 2);
	// void() ad_zombie_painc6 =[ $painc6, ad_zombie_painc7 ] {};
	QCPP_STATE(136.0f, G->ad_zombie_painc7);
}

// ad/ad_mon_zombie.qc:251
void ad_zombie_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc7, 2);
	// void() ad_zombie_painc7 =[ $painc7, ad_zombie_painc8 ] {};
	QCPP_STATE(137.0f, G->ad_zombie_painc8);
}

// ad/ad_mon_zombie.qc:252
void ad_zombie_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc8, 2);
	// void() ad_zombie_painc8 =[ $painc8, ad_zombie_painc9 ] {};
	QCPP_STATE(138.0f, G->ad_zombie_painc9);
}

// ad/ad_mon_zombie.qc:253
void ad_zombie_painc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc9, 2);
	// void() ad_zombie_painc9 =[ $painc9, ad_zombie_painc10 ] {};
	QCPP_STATE(139.0f, G->ad_zombie_painc10);
}

// ad/ad_mon_zombie.qc:254
void ad_zombie_painc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc10, 2);
	// void() ad_zombie_painc10 =[ $painc10, ad_zombie_painc11 ] {};
	QCPP_STATE(140.0f, G->ad_zombie_painc11);
}

// ad/ad_mon_zombie.qc:255
void ad_zombie_painc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc11, 3);
	// void() ad_zombie_painc11 =[ $painc11, ad_zombie_painc12 ] {ad_ai_painforward(1);};
	QCPP_STATE(141.0f, G->ad_zombie_painc12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549274, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_zombie.qc:256
void ad_zombie_painc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc12, 3);
	// void() ad_zombie_painc12 =[ $painc12, ad_zombie_painc13 ] {ad_ai_painforward(1);};
	QCPP_STATE(142.0f, G->ad_zombie_painc13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549278, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_zombie.qc:257
void ad_zombie_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc13, 2);
	// void() ad_zombie_painc13 =[ $painc13, ad_zombie_painc14 ] {};
	QCPP_STATE(143.0f, G->ad_zombie_painc14);
}

// ad/ad_mon_zombie.qc:258
void ad_zombie_painc14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc14, 2);
	// void() ad_zombie_painc14 =[ $painc14, ad_zombie_painc15 ] {};
	QCPP_STATE(144.0f, G->ad_zombie_painc15);
}

// ad/ad_mon_zombie.qc:259
void ad_zombie_painc15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc15, 2);
	// void() ad_zombie_painc15 =[ $painc15, ad_zombie_painc16 ] {};
	QCPP_STATE(145.0f, G->ad_zombie_painc16);
}

// ad/ad_mon_zombie.qc:260
void ad_zombie_painc16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc16, 2);
	// void() ad_zombie_painc16 =[ $painc16, ad_zombie_painc17 ] {};
	QCPP_STATE(146.0f, G->ad_zombie_painc17);
}

// ad/ad_mon_zombie.qc:261
void ad_zombie_painc17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc17, 2);
	// void() ad_zombie_painc17 =[ $painc17, ad_zombie_painc18 ] {};
	QCPP_STATE(147.0f, G->ad_zombie_painc18);
}

// ad/ad_mon_zombie.qc:262
void ad_zombie_painc18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painc18, 2);
	// void() ad_zombie_painc18 =[ $painc18, ad_zombie_run1 ] {};
	QCPP_STATE(148.0f, G->ad_zombie_run1);
}

// ad/ad_mon_zombie.qc:265
void ad_zombie_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind1, 3);
	// void() ad_zombie_paind1 =[ $paind1, ad_zombie_paind2 ] {ad_zombie_sound(4);};
	QCPP_STATE(149.0f, G->ad_zombie_paind2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(549294, 1, qct::ad_zombie_sound);
}

// ad/ad_mon_zombie.qc:266
void ad_zombie_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind2, 2);
	// void() ad_zombie_paind2 =[ $paind2, ad_zombie_paind3 ] {};
	QCPP_STATE(150.0f, G->ad_zombie_paind3);
}

// ad/ad_mon_zombie.qc:267
void ad_zombie_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind3, 2);
	// void() ad_zombie_paind3 =[ $paind3, ad_zombie_paind4 ] {};
	QCPP_STATE(151.0f, G->ad_zombie_paind4);
}

// ad/ad_mon_zombie.qc:268
void ad_zombie_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind4, 2);
	// void() ad_zombie_paind4 =[ $paind4, ad_zombie_paind5 ] {};
	QCPP_STATE(152.0f, G->ad_zombie_paind5);
}

// ad/ad_mon_zombie.qc:269
void ad_zombie_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind5, 2);
	// void() ad_zombie_paind5 =[ $paind5, ad_zombie_paind6 ] {};
	QCPP_STATE(153.0f, G->ad_zombie_paind6);
}

// ad/ad_mon_zombie.qc:270
void ad_zombie_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind6, 2);
	// void() ad_zombie_paind6 =[ $paind6, ad_zombie_paind7 ] {};
	QCPP_STATE(154.0f, G->ad_zombie_paind7);
}

// ad/ad_mon_zombie.qc:271
void ad_zombie_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind7, 2);
	// void() ad_zombie_paind7 =[ $paind7, ad_zombie_paind8 ] {};
	QCPP_STATE(155.0f, G->ad_zombie_paind8);
}

// ad/ad_mon_zombie.qc:272
void ad_zombie_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind8, 2);
	// void() ad_zombie_paind8 =[ $paind8, ad_zombie_paind9 ] {};
	QCPP_STATE(156.0f, G->ad_zombie_paind9);
}

// ad/ad_mon_zombie.qc:273
void ad_zombie_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind9, 3);
	// void() ad_zombie_paind9 =[ $paind9, ad_zombie_paind10 ] {ad_ai_pain(1);};
	QCPP_STATE(157.0f, G->ad_zombie_paind10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549312, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:274
void ad_zombie_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind10, 2);
	// void() ad_zombie_paind10 =[ $paind10, ad_zombie_paind11 ] {};
	QCPP_STATE(158.0f, G->ad_zombie_paind11);
}

// ad/ad_mon_zombie.qc:275
void ad_zombie_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind11, 2);
	// void() ad_zombie_paind11 =[ $paind11, ad_zombie_paind12 ] {};
	QCPP_STATE(159.0f, G->ad_zombie_paind12);
}

// ad/ad_mon_zombie.qc:276
void ad_zombie_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind12, 2);
	// void() ad_zombie_paind12 =[ $paind12, ad_zombie_paind13 ] {};
	QCPP_STATE(160.0f, G->ad_zombie_paind13);
}

// ad/ad_mon_zombie.qc:277
void ad_zombie_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paind13, 2);
	// void() ad_zombie_paind13 =[ $paind13, ad_zombie_run1 ] {};
	QCPP_STATE(161.0f, G->ad_zombie_run1);
}

// ad/ad_mon_zombie.qc:282
void ad_zombie_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb1, 4);
	const Ent self = game::self ();
	// void() ad_zombie_painb1 =[ $painb1, ad_zombie_painb2 ] {self.ad_inpain = 2;};
	QCPP_STATE(103.0f, G->ad_zombie_painb2);
	self.set (&qfields::ad_inpain, 2.0f);
}

// ad/ad_mon_zombie.qc:283
void ad_zombie_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb2, 3);
	// void() ad_zombie_painb2 =[ $painb2, ad_zombie_painb3 ] {ad_ai_pain(2);};
	QCPP_STATE(104.0f, G->ad_zombie_painb3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(549328, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:284
void ad_zombie_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb3, 3);
	// void() ad_zombie_painb3 =[ $painb3, ad_zombie_painb4 ] {ad_ai_pain(8);};
	QCPP_STATE(105.0f, G->ad_zombie_painb4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(549332, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:285
void ad_zombie_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb4, 3);
	// void() ad_zombie_painb4 =[ $painb4, ad_zombie_painb5 ] {ad_ai_pain(6);};
	QCPP_STATE(106.0f, G->ad_zombie_painb5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(549336, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:286
void ad_zombie_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb5, 3);
	// void() ad_zombie_painb5 =[ $painb5, ad_zombie_painb6 ] {ad_ai_pain(2);};
	QCPP_STATE(107.0f, G->ad_zombie_painb6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(549340, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:287
void ad_zombie_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb6, 2);
	// void() ad_zombie_painb6 =[ $painb6, ad_zombie_painb7 ] {};
	QCPP_STATE(108.0f, G->ad_zombie_painb7);
}

// ad/ad_mon_zombie.qc:288
void ad_zombie_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb7, 3);
	// void() ad_zombie_painb7 =[ $painb7, ad_zombie_painb8 ] {ad_zombie_sound(5);};
	QCPP_STATE(109.0f, G->ad_zombie_painb8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(549346, 1, qct::ad_zombie_sound);
}

// ad/ad_mon_zombie.qc:289
void ad_zombie_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb8, 4);
	const Ent self = game::self ();
	// void() ad_zombie_painb8 =[ $painb8, ad_zombie_painb9 ] {self.solid = ad_SOLID_NOT;};
	QCPP_STATE(110.0f, G->ad_zombie_painb9);
	self.set (&qfields::solid, 0.0f);
}

// ad/ad_mon_zombie.qc:290
void ad_zombie_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb9, 3);
	// void() ad_zombie_painb9 =[ $painb9, ad_zombie_painb9 ] {
	QCPP_STATE(111.0f, G->ad_zombie_painb9);
	// ad_zombie_onground(ad_MONAI_ZOMBIEUPB);};
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	QCPP_CALL(549354, 1, qct::ad_zombie_onground);
}

// ad/ad_mon_zombie.qc:294
void ad_zombie_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb10, 2);
	// void() ad_zombie_painb10 =[ $painb10, ad_zombie_painb11 ] {};
	QCPP_STATE(112.0f, G->ad_zombie_painb11);
}

// ad/ad_mon_zombie.qc:295
void ad_zombie_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb11, 2);
	// void() ad_zombie_painb11 =[ $painb11, ad_zombie_painb12 ] {};
	QCPP_STATE(113.0f, G->ad_zombie_painb12);
}

// ad/ad_mon_zombie.qc:296
void ad_zombie_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb12, 2);
	// void() ad_zombie_painb12 =[ $painb12, ad_zombie_painb13 ] {};
	QCPP_STATE(114.0f, G->ad_zombie_painb13);
}

// ad/ad_mon_zombie.qc:297
void ad_zombie_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb13, 2);
	// void() ad_zombie_painb13 =[ $painb13, ad_zombie_painb14 ] {};
	QCPP_STATE(115.0f, G->ad_zombie_painb14);
}

// ad/ad_mon_zombie.qc:298
void ad_zombie_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb14, 2);
	// void() ad_zombie_painb14 =[ $painb14, ad_zombie_painb15 ] {};
	QCPP_STATE(116.0f, G->ad_zombie_painb15);
}

// ad/ad_mon_zombie.qc:299
void ad_zombie_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb15, 2);
	// void() ad_zombie_painb15 =[ $painb15, ad_zombie_painb16 ] {};
	QCPP_STATE(117.0f, G->ad_zombie_painb16);
}

// ad/ad_mon_zombie.qc:300
void ad_zombie_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb16, 2);
	// void() ad_zombie_painb16 =[ $painb16, ad_zombie_painb17 ] {};
	QCPP_STATE(118.0f, G->ad_zombie_painb17);
}

// ad/ad_mon_zombie.qc:301
void ad_zombie_painb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb17, 2);
	// void() ad_zombie_painb17 =[ $painb17, ad_zombie_painb18 ] {};
	QCPP_STATE(119.0f, G->ad_zombie_painb18);
}

// ad/ad_mon_zombie.qc:302
void ad_zombie_painb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb18, 2);
	// void() ad_zombie_painb18 =[ $painb18, ad_zombie_painb19 ] {};
	QCPP_STATE(120.0f, G->ad_zombie_painb19);
}

// ad/ad_mon_zombie.qc:303
void ad_zombie_painb19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb19, 2);
	// void() ad_zombie_painb19 =[ $painb19, ad_zombie_painb20 ] {};
	QCPP_STATE(121.0f, G->ad_zombie_painb20);
}

// ad/ad_mon_zombie.qc:304
void ad_zombie_painb20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb20, 2);
	// void() ad_zombie_painb20 =[ $painb20, ad_zombie_painb21 ] {};
	QCPP_STATE(122.0f, G->ad_zombie_painb21);
}

// ad/ad_mon_zombie.qc:305
void ad_zombie_painb21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb21, 2);
	// void() ad_zombie_painb21 =[ $painb21, ad_zombie_painb22 ] {};
	QCPP_STATE(123.0f, G->ad_zombie_painb22);
}

// ad/ad_mon_zombie.qc:306
void ad_zombie_painb22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb22, 2);
	// void() ad_zombie_painb22 =[ $painb22, ad_zombie_painb23 ] {};
	QCPP_STATE(124.0f, G->ad_zombie_painb23);
}

// ad/ad_mon_zombie.qc:307
void ad_zombie_painb23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb23, 2);
	// void() ad_zombie_painb23 =[ $painb23, ad_zombie_painb24 ] {};
	QCPP_STATE(125.0f, G->ad_zombie_painb24);
}

// ad/ad_mon_zombie.qc:308
void ad_zombie_painb24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb24, 2);
	// void() ad_zombie_painb24 =[ $painb24, ad_zombie_painb25 ] {};
	QCPP_STATE(126.0f, G->ad_zombie_painb25);
}

// ad/ad_mon_zombie.qc:309
void ad_zombie_painb25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb25, 3);
	// void() ad_zombie_painb25 =[ $painb25, ad_zombie_painb26 ] {ad_monster_footstep(ad_FALSE); ad_ai_painforward(1);};
	QCPP_STATE(127.0f, G->ad_zombie_painb26);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(549388, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549390, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_zombie.qc:310
void ad_zombie_painb26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb26, 2);
	// void() ad_zombie_painb26 =[ $painb26, ad_zombie_painb27 ] {};
	QCPP_STATE(128.0f, G->ad_zombie_painb27);
}

// ad/ad_mon_zombie.qc:311
void ad_zombie_painb27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb27, 2);
	// void() ad_zombie_painb27 =[ $painb27, ad_zombie_painb28 ] {};
	QCPP_STATE(129.0f, G->ad_zombie_painb28);
}

// ad/ad_mon_zombie.qc:312
void ad_zombie_painb28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_painb28, 5);
	const Ent self = game::self ();
	// void() ad_zombie_painb28 =[ $painb28, ad_zombie_run1  ] {
	QCPP_STATE(130.0f, G->ad_zombie_run1);
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets();
	}
	// };
}

// ad/ad_mon_zombie.qc:321
void ad_zombie_paine1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine1, 4);
	const Ent self = game::self ();
	// void() ad_zombie_paine1 =[ $paine1, ad_zombie_paine2 ] {self.ad_inpain = 2;};
	QCPP_STATE(162.0f, G->ad_zombie_paine2);
	self.set (&qfields::ad_inpain, 2.0f);
}

// ad/ad_mon_zombie.qc:322
void ad_zombie_paine2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine2, 3);
	// void() ad_zombie_paine2 =[ $paine2, ad_zombie_paine3 ] {ad_ai_pain(8);};
	QCPP_STATE(163.0f, G->ad_zombie_paine3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(549413, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:323
void ad_zombie_paine3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine3, 3);
	// void() ad_zombie_paine3 =[ $paine3, ad_zombie_paine4 ] {ad_ai_pain(5);};
	QCPP_STATE(164.0f, G->ad_zombie_paine4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(549417, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:324
void ad_zombie_paine4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine4, 3);
	// void() ad_zombie_paine4 =[ $paine4, ad_zombie_paine5 ] {ad_ai_pain(3);};
	QCPP_STATE(165.0f, G->ad_zombie_paine5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549421, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:325
void ad_zombie_paine5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine5, 3);
	// void() ad_zombie_paine5 =[ $paine5, ad_zombie_paine6 ] {ad_ai_pain(1);};
	QCPP_STATE(166.0f, G->ad_zombie_paine6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549425, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:326
void ad_zombie_paine6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine6, 3);
	// void() ad_zombie_paine6 =[ $paine6, ad_zombie_paine7 ] {ad_ai_pain(2);};
	QCPP_STATE(167.0f, G->ad_zombie_paine7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(549429, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:327
void ad_zombie_paine7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine7, 3);
	// void() ad_zombie_paine7 =[ $paine7, ad_zombie_paine8 ] {ad_ai_pain(1);};
	QCPP_STATE(168.0f, G->ad_zombie_paine8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549433, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:328
void ad_zombie_paine8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine8, 3);
	// void() ad_zombie_paine8 =[ $paine8, ad_zombie_paine9 ] {ad_ai_pain(1);};
	QCPP_STATE(169.0f, G->ad_zombie_paine9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549437, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:329
void ad_zombie_paine9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine9, 3);
	// void() ad_zombie_paine9 =[ $paine9, ad_zombie_paine10 ] {ad_ai_pain(2);};
	QCPP_STATE(170.0f, G->ad_zombie_paine10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(549441, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:330
void ad_zombie_paine10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine10, 3);
	// void() ad_zombie_paine10 =[ $paine10, ad_zombie_paine11 ] {ad_zombie_sound(5);};
	QCPP_STATE(171.0f, G->ad_zombie_paine11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(549445, 1, qct::ad_zombie_sound);
}

// ad/ad_mon_zombie.qc:331
void ad_zombie_paine11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine11, 4);
	const Ent self = game::self ();
	// void() ad_zombie_paine11 =[ $paine11, ad_zombie_paine12 ] {self.solid = ad_SOLID_NOT;};
	QCPP_STATE(172.0f, G->ad_zombie_paine12);
	self.set (&qfields::solid, 0.0f);
}

// ad/ad_mon_zombie.qc:332
void ad_zombie_paine12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine12, 3);
	// void() ad_zombie_paine12 =[ $paine12, ad_zombie_paine12 ] {
	QCPP_STATE(173.0f, G->ad_zombie_paine12);
	// ad_zombie_onground(ad_MONAI_ZOMBIEUPE);};
	F(OFS_PARM0) = G->FL_CLIENT_;
	QCPP_CALL(549453, 1, qct::ad_zombie_onground);
}

// ad/ad_mon_zombie.qc:336
void ad_zombie_paine13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine13, 2);
	// void() ad_zombie_paine13 =[ $paine13, ad_zombie_paine14 ] {};
	QCPP_STATE(174.0f, G->ad_zombie_paine14);
}

// ad/ad_mon_zombie.qc:337
void ad_zombie_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine14, 2);
	// void() ad_zombie_paine14 =[ $paine14, ad_zombie_paine15 ] {};
	QCPP_STATE(175.0f, G->ad_zombie_paine15);
}

// ad/ad_mon_zombie.qc:338
void ad_zombie_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine15, 2);
	// void() ad_zombie_paine15 =[ $paine15, ad_zombie_paine16 ] {};
	QCPP_STATE(176.0f, G->ad_zombie_paine16);
}

// ad/ad_mon_zombie.qc:339
void ad_zombie_paine16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine16, 2);
	// void() ad_zombie_paine16 =[ $paine16, ad_zombie_paine17 ] {};
	QCPP_STATE(177.0f, G->ad_zombie_paine17);
}

// ad/ad_mon_zombie.qc:340
void ad_zombie_paine17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine17, 2);
	// void() ad_zombie_paine17 =[ $paine17, ad_zombie_paine18 ] {};
	QCPP_STATE(178.0f, G->ad_zombie_paine18);
}

// ad/ad_mon_zombie.qc:341
void ad_zombie_paine18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine18, 2);
	// void() ad_zombie_paine18 =[ $paine18, ad_zombie_paine19 ] {};
	QCPP_STATE(179.0f, G->ad_zombie_paine19);
}

// ad/ad_mon_zombie.qc:342
void ad_zombie_paine19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine19, 2);
	// void() ad_zombie_paine19 =[ $paine19, ad_zombie_paine20 ] {};
	QCPP_STATE(180.0f, G->ad_zombie_paine20);
}

// ad/ad_mon_zombie.qc:343
void ad_zombie_paine20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine20, 2);
	// void() ad_zombie_paine20 =[ $paine20, ad_zombie_paine21 ] {};
	QCPP_STATE(181.0f, G->ad_zombie_paine21);
}

// ad/ad_mon_zombie.qc:344
void ad_zombie_paine21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine21, 2);
	// void() ad_zombie_paine21 =[ $paine21, ad_zombie_paine22 ] {};
	QCPP_STATE(182.0f, G->ad_zombie_paine22);
}

// ad/ad_mon_zombie.qc:345
void ad_zombie_paine22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine22, 2);
	// void() ad_zombie_paine22 =[ $paine22, ad_zombie_paine23 ] {};
	QCPP_STATE(183.0f, G->ad_zombie_paine23);
}

// ad/ad_mon_zombie.qc:346
void ad_zombie_paine23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine23, 2);
	// void() ad_zombie_paine23 =[ $paine23, ad_zombie_paine24 ] {};
	QCPP_STATE(184.0f, G->ad_zombie_paine24);
}

// ad/ad_mon_zombie.qc:347
void ad_zombie_paine24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine24, 3);
	// void() ad_zombie_paine24 =[ $paine24, ad_zombie_paine25 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(185.0f, G->ad_zombie_paine25);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(549479, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_zombie.qc:348
void ad_zombie_paine25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine25, 3);
	// void() ad_zombie_paine25 =[ $paine25, ad_zombie_paine26 ] {ad_ai_painforward(5);};
	QCPP_STATE(186.0f, G->ad_zombie_paine26);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(549483, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_zombie.qc:349
void ad_zombie_paine26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine26, 3);
	// void() ad_zombie_paine26 =[ $paine26, ad_zombie_paine27 ] {ad_ai_painforward(3);};
	QCPP_STATE(187.0f, G->ad_zombie_paine27);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549487, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_zombie.qc:350
void ad_zombie_paine27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine27, 3);
	// void() ad_zombie_paine27 =[ $paine27, ad_zombie_paine28 ] {ad_ai_painforward(1);};
	QCPP_STATE(188.0f, G->ad_zombie_paine28);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549491, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_zombie.qc:351
void ad_zombie_paine28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine28, 3);
	// void() ad_zombie_paine28 =[ $paine28, ad_zombie_paine29 ] {ad_ai_pain(1);};
	QCPP_STATE(189.0f, G->ad_zombie_paine29);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549495, 1, qct::ad_ai_pain);
}

// ad/ad_mon_zombie.qc:352
void ad_zombie_paine29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine29, 2);
	// void() ad_zombie_paine29 =[ $paine29, ad_zombie_paine30 ] {};
	QCPP_STATE(190.0f, G->ad_zombie_paine30);
}

// ad/ad_mon_zombie.qc:353
void ad_zombie_paine30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_paine30, 5);
	const Ent self = game::self ();
	// void() ad_zombie_paine30 =[ $paine30, ad_zombie_run1  ] {
	QCPP_STATE(191.0f, G->ad_zombie_run1);
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets();
	}
	// };
}

// ad/ad_mon_zombie.qc:368
void ad_zombie_pain (int, int ad_attacker, float ad_take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_pain, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.deadflag > ad_DEAD_NO) return;
	if (self->deadflag > G->cVR_OffHand)
	{
		return;
	}
	// self.health = self.max_health;
	t1 = QCPP_ADDRESS(G->self, fld::health, 549515);
	QCPP_STOREP(t1, QI(self->max_health));
	// if (self.ad_inpain > 0 && self.ad_axhitme == 2) {
	t0 = self->ad_inpain > 0.0f;
	if (QI(t0))
	{
		t1 = QI(self->ad_axhitme == 2.0f);
	}
	if (t0 && QF(t1))
	{
		// self.ad_axhitme = 0;    // Reset axe
		self.set (&qfields::ad_axhitme, 0.0f);
		// self.health = self.ad_gibhealth; // Reset Health
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed (self, ad_attacker);  // Gib time
		qc::ad_Killed(G->self.ofs (), ad_attacker);
		// return;
		return;
	}
	// else self.ad_axhitme = 0; // Reset axe
	self.set (&qfields::ad_axhitme, 0.0f);
	// if (ad_take < ad_MONAI_ZOMBIELOW_DAM || self.ad_inpain == 2) return;
	t0 = ad_take < G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	if (!QI(t0))
	{
		t1 = QI(self->ad_inpain == 2.0f);
	}
	if (t0 || QF(t1))
	{
		return;
	}
	// if (ad_take > ad_MONAI_ZOMBIEHGH_DAM) {
	if (ad_take > G->SVC_FOUNDSECRET_)
	{
		// ad_zombie_paine1();
		qc::ad_zombie_paine1();
		// return;
		return;
	}
	// if (self.lefty < time && self.ad_inpain == 1) {
	t0 = self->lefty < G->time;
	if (QI(t0))
	{
		t1 = QI(self->ad_inpain == 1.0f);
	}
	if (t0 && QF(t1))
	{
		// ad_zombie_paine1 ();
		qc::ad_zombie_paine1();
		// return;
		return;
	}
	// if (self.ad_inpain) return; // Already in minor pain
	if (self->ad_inpain != 0.0f)
	{
		return;
	}
	// self.ad_inpain = 1;   // Minor pain active
	self.set (&qfields::ad_inpain, 1.0f);
	// self.lefty = time + 0.5; // Wait for second hit
	self.set (&qfields::lefty, G->time + 0.5f);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip < 0.25) ad_zombie_paina1 ();  // 12 frames (bent over, short)
	if (self->lip < 0.25f)
	{
		qc::ad_zombie_paina1();
		// };
		return;
	}
	// else if (self.lip < 0.5) ad_zombie_painb1 (); // 28 frames (9 = on ground)
	if (self->lip < 0.5f)
	{
		qc::ad_zombie_painb1();
		// };
		return;
	}
	// else if (self.lip < 0.75) ad_zombie_painc1 (); // 18 frames (bent over, long)
	if (self->lip < 0.75f)
	{
		qc::ad_zombie_painc1();
		// };
		return;
	}
	// else ad_zombie_paind1 ();      // 13 frames (slight hit)
	qc::ad_zombie_paind1();
	// };
}

// ad/ad_mon_zombie.qc:426
void ad_zombie_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_wakeup, 5);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_gibbed || self.deadflag) return; // Do nothing dead (QVR: or killed whole, beheaded)
	t0 = self->ad_gibbed;
	if (t0 || self->deadflag)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // No more using at this point
	self.set (&qfields::use, G->ad_SUB_Null);
	// if (!self.enemy) ad_FindTarget();  // If no enemy, look around?
	if (!self->enemy)
	{
		qc::ad_FindTarget();
	}
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (!ad_walkmove (0, 0))
	t0 = qc::ad_walkmove(0.0f, 0.0f);
	if (!QI(t0))
	{
		// self.ad_inpain = 2;    // On ground
		self.set (&qfields::ad_inpain, 2.0f);
		// self.nextthink = time + 0.1; // Keep checking
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = self.ad_th_wakeup; // Same function
		self.set (&qfields::think, self->ad_th_wakeup);
		// self.solid = ad_SOLID_NOT;   // No world interaction yet
		self.set (&qfields::solid, 0.0f);
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
		// if (self.count > ad_MONAI_ZOMBGRDBLOCK) {
		if (!(self->count > G->VR_GRENSHOT_KNOCK_MIN_)) goto s549650;
		// self.health = self.ad_gibhealth; // Gib time
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);    // Register death
		qc::ad_Killed(G->self.ofs (), G->self.ofs ());
		// return;
		return;
	}
	// self.ad_bodyonflr = "";   // Body is chop proof!
	self.set (&qfields::ad_bodyonflr, game::Str (QSTR(53425, "")));
	// self.ad_inpain = 2;    // Animation not finished
	self.set (&qfields::ad_inpain, 2.0f);
	// ad_zombie_sound(6);    // Wake up sound
	qc::ad_zombie_sound(6.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.use = ad_monster_use;   // Just in case interruption
	self.set (&qfields::use, G->ad_monster_use);
	// if (self.ad_zombieflr == ad_MONAI_ZOMBIEUPB) self.think = ad_zombie_painb10;
	if (self->ad_zombieflr == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::think, G->ad_zombie_painb10);
		// };
		return;
	}
	// else self.think = ad_zombie_paine13;
	self.set (&qfields::think, G->ad_zombie_paine13);
	// };
s549650:
}

// ad/ad_mon_zombie.qc:468
void ad_zombie_onground (float ad_frameno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_onground, 13);
	const Ent self = game::self ();
	float t0;
	int t1;
	// self.health = self.max_health; // reset health
	self.set (&qfields::health, self->max_health);
	// self.ad_inpain = 2;    // Lying on floor, no pain
	self.set (&qfields::ad_inpain, 2.0f);
	// self.count = 0;     // Reset get up tries
	self.set (&qfields::count, 0.0f);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	self.set (&qfields::solid, 0.0f);
	// self.ad_bodyonflr = ad_MON_ONFLR;  // mark body for the chop
	self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
	// if (ad_frameno == ad_MONAI_ZOMBIEFLR) {
	if (ad_frameno == G->TRUE_)
	{
		// self.nextthink = self.ad_pausetime;
		t1 = QCPP_ADDRESS(G->self, fld::nextthink, 549665);
		QCPP_STOREP(t1, QI(self->ad_pausetime));
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
		// if (self.aflag < 1 || self.aflag > 2) {
		t0 = self->aflag < 1.0f;
		if (!QI(t0))
		{
			t1 = QI(self->aflag > 2.0f);
		}
		if (t0 || QF(t1))
		{
			// if (random() < 0.5) self.aflag = 1;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				self.set (&qfields::aflag, 1.0f);
				// else self.aflag = 2;
			}
			else
			{
				self.set (&qfields::aflag, 2.0f);
				// if (self.aflag == 1) {
			}
		}
		if (self->aflag == 1.0f)
		{
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPB;
			self.set (&qfields::ad_zombieflr, G->VR_ATT_DAGGER_);
			// self.frame = $painb9;
			self.set (&qfields::frame, 111.0f);
			// else {
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPE;
		}
		else
		{
			self.set (&qfields::ad_zombieflr, G->FL_CLIENT_);
			// self.frame = $paine12;
			self.set (&qfields::frame, 173.0f);
			// if (self.angles_y < 1) self.angles_y = rint(random()*359);
		}
		if (self->angles.y < 1.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
			QSETF(G->self, fld::angles_y, 549702, F(OFS_RETURN));
		}
		// self.use = self.ad_th_wakeup;
		self.set (&qfields::use, self->ad_th_wakeup);
		// self.fixangle = ad_TRUE;
		self.set (&qfields::fixangle, G->TRUE_);
		// self.aflag = 0;
		self.set (&qfields::aflag, 0.0f);
		// };
		return;
	}
	// self.ad_zombieflr = ad_frameno; // Wakeup pose for later
	self.set (&qfields::ad_zombieflr, ad_frameno);
	// self.nextthink = self.nextthink + ad_MONAI_ZOMBGRDTIMER;
	self.set (&qfields::nextthink, self->nextthink + G->VR_ATT_DAGGER_);
	// self.think = self.ad_th_wakeup;
	self.set (&qfields::think, self->ad_th_wakeup);
	// };
}

// ad/ad_mon_zombie.qc:523
void ad_zombie_sound (float ad_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_sound, 3);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_SPAWN_NOIDLE && ad_type < 3) return;
	t0 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t1 = ad_type < 3.0f;
	if (t0 && t1)
	{
		return;
	}
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (ad_type == 1) {
	if (ad_type == 1.0f)
	{
		// if (self.lip < 0.1)
		if (!(self->lip < 0.100000001f)) goto s549859;
		// sound (self, ad_CHAN_VOICE, "zombie/idle_w2.wav", 1, ad_ATTN_STATIC);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55624, "zombie/idle_w2.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// else if (ad_type == 2 && self.ad_idletimer < time) {
	t0 = ad_type == 2.0f;
	if (QI(t0))
	{
		t1 = self->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random() * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::ad_idletimer, t0);
		// if (self.lip < 0.2)
		if (!(self->lip < 0.200000003f)) goto s549859;
		// sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 3 && self.ad_idletimer < time) {
	t0 = ad_type == 3.0f;
	if (QI(t0))
	{
		t1 = self->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random() * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::ad_idletimer, t0);
		// if (self.lip < 0.2) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (self->lip < 0.200000003f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
		}
		// if (self.lip > 0.8) sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
		if (!(self->lip > 0.800000012f)) goto s549859;
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55617, "zombie/z_idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 4) {
	if (ad_type == 4.0f)
	{
		// if (self.lip < 0.25) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.25f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			goto s549859;
		}
		if (!(self->lip < 0.5f)) goto s549859;
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_type == 5) {
	if (ad_type == 5.0f)
	{
		// sound (self, ad_CHAN_BODY, "zombie/z_fall.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55622, "zombie/z_fall.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_type == 6) {
	if (ad_type == 6.0f)
	{
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (self->lip < 0.5f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
			// else sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
			goto s549859;
		}
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55617, "zombie/z_idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 7) {
	if (ad_type == 7.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "zombie/z_shot1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(55618, "zombie/z_shot1.wav"), 1.0f, G->TRUE_);
	}
	// };
s549859:
}

// ad/ad_mon_zombie.qc:562
void ad_zombie_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_die, 4);
	// self.health = self.ad_gibhealth; // Force gib
	game::self ().set (&qfields::health, E(G->self)->ad_gibhealth);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// };
}

// ad/ad_mon_zombie.qc:568
void ad_zombie_cruc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc1, 3);
	// void() ad_zombie_cruc1 = [$cruc_1,ad_zombie_cruc2] {ad_zombie_sound(1);};
	QCPP_STATE(192.0f, G->ad_zombie_cruc2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549867, 1, qct::ad_zombie_sound);
}

// ad/ad_mon_zombie.qc:569
void ad_zombie_cruc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc2, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_zombie_cruc2 = [$cruc_2,ad_zombie_cruc3] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(193.0f, G->ad_zombie_cruc3);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:570
void ad_zombie_cruc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc3, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_zombie_cruc3 = [$cruc_3,ad_zombie_cruc4] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(194.0f, G->ad_zombie_cruc4);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:571
void ad_zombie_cruc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc4, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_zombie_cruc4 = [$cruc_4,ad_zombie_cruc5] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(195.0f, G->ad_zombie_cruc5);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:572
void ad_zombie_cruc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc5, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_zombie_cruc5 = [$cruc_5,ad_zombie_cruc6] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(196.0f, G->ad_zombie_cruc6);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:573
void ad_zombie_cruc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc6, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_zombie_cruc6 = [$cruc_6,ad_zombie_cruc1] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(197.0f, G->ad_zombie_cruc1);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:577
void ad_zombie_cruc_pain (int, int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc_pain, 6);
	const Ent self = game::self ();
	float t0;
	// self.health = self.max_health;    // reset health
	self.set (&qfields::health, self->max_health);
	// if (self.ad_pain_finished < time) ad_zombie_sound(4);
	if (self->ad_pain_finished < G->time)
	{
		qc::ad_zombie_sound(4.0f);
	}
	// self.ad_pain_finished = time + 1 + random();
	t0 = G->time + 1.0f;
	t0 = t0 + qbi::random();
	self.set (&qfields::ad_pain_finished, t0);
	// };
}

// ad/ad_mon_zombie.qc:586
void ad_zombie_cruc_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc_spawn, 9);
	const Ent self = game::self ();
	// self.use = ad_SUB_Null;    // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.solid = ad_SOLID_BBOX;   // Interact with objects
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_FLY;  // Cannot be movetype_none
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// setmodel(self, self.mdl);   // Nail to cross
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.ad_randomskin = 4;
	self.set (&qfields::ad_randomskin, 4.0f);
	// if (self.ad_exactskin > 0) self.skin = rint(self.ad_exactskin);
	if (self->ad_exactskin > 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(self->ad_exactskin);
		self.set (&qfields::skin, F(OFS_RETURN));
		// else self.skin = rint(random()*(self.ad_randomskin-1));
	}
	else
	{
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * (self->ad_randomskin + -1.0f));
		self.set (&qfields::skin, F(OFS_RETURN));
		// if (self.skin < 0) self.skin = 0; // Double check no negatives
	}
	if (self->skin < 0.0f)
	{
		self.set (&qfields::skin, 0.0f);
	}
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.velocity = '0 0 0';   // Make sure stationary
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;   // used to stop death re-triggering
	self.set (&qfields::deadflag, 0.0f);
	// self.view_ofs = '0 0 -24';   // Standard setup
	self.set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, -24.0f));
	// self.ad_pain_timeout = 1;    // Default
	self.set (&qfields::ad_pain_timeout, 1.0f);
	// ad_zombie_cruc1 ();     // Time to do some moaning
	qc::ad_zombie_cruc1();
	// };
}

// ad/ad_mon_zombie.qc:610
void ad_zombie_cruc_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc_setup, 27);
	const Ent self = game::self ();
	int t0, t1;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_zombie_cruc1;
	self.set (&qfields::ad_th_run, G->ad_zombie_cruc1);
	self.set (&qfields::ad_th_walk, G->ad_zombie_cruc1);
	self.set (&qfields::ad_th_stand, G->ad_zombie_cruc1);
	// self.ad_th_pain = ad_zombie_cruc_pain; self.ad_th_die = ad_zombie_die;
	self.set (&qfields::ad_th_pain, G->ad_zombie_cruc_pain);
	self.set (&qfields::ad_th_die, G->ad_zombie_die);
	// self.ad_gibbed = ad_FALSE;    // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.health = self.max_health = 60; // Save for later
	self.set (&qfields::max_health, 60.0f);
	self.set (&qfields::health, 60.0f);
	// self.ad_gibhealth = 0 - self.health; // Work out damage trigger
	self.set (&qfields::ad_gibhealth, 0.0f - self->health);
	// self.ad_pain_flinch = 10;    // Always in pain
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_nomonstercount = ad_TRUE;   // Don't include in initial total
	self.set (&qfields::ad_nomonstercount, G->TRUE_);
	// if (self.angles_y < 0) self.angles_y = 0;
	if (self->angles.y < 0.0f)
	{
		QSETF(G->self, fld::angles_y, 549997, 0.0f);
	}
	// if (self.angles_y > 360) self.angles_y = 360;
	if (self->angles.y > 360.0f)
	{
		QSETF(G->self, fld::angles_y, 550002, 360.0f);
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_ONFLOOR);
	t0 = QI(self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	self.set (&qfields::spawnflags, QF(t0));
	// self.flags = ad_FL_MONSTER;   // Always reset this flag
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.effects = 0;     // Always reset
	self.set (&qfields::effects, 0.0f);
	// self.oldorigin = self.origin;  // Save origin
	self.set (&qfields::oldorigin, self->origin);
	// self.ad_bbmins = '-8 -8 -24';   // Narrow pole
	self.set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -24.0f));
	// self.ad_bbmaxs = '8 8 32';
	self.set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 32.0f));
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// setmodel(self, ad_string_null);
		QBUILTIN(qb::setmodel, G->self, G->ad_string_null);
		// self.solid = ad_SOLID_NOT;    // No world interaction
		self.set (&qfields::solid, 0.0f);
		// self.use = ad_zombie_cruc_spawn;  // Wait for trigger
		self.set (&qfields::use, G->ad_zombie_cruc_spawn);
		// };
		return;
	}
	// self.nextthink = time + 0.1 + random()*0.4;
	t0 = QI(G->time + 0.100000001f);
	t1 = QI(qbi::random() * 0.400000006f);
	t0 = QI(QF(t0) + QF(t1));
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_zombie_cruc_spawn;
	self.set (&qfields::think, G->ad_zombie_cruc_spawn);
	// };
}

// ad/ad_mon_zombie.qc:651
void ad_monster_zombie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_zombie, 1);
	float t0, t1;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.ad_classtype != ad_CT_MONMUMMY) {
	if (E(G->self)->ad_classtype != G->ad_CT_MONMUMMY)
	{
		// if (self.spawnflags & ad_MON_ZOMCRUCIFIED || self.spawnflags & ad_MON_ZOMBAMBUSH) {
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			t1 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		}
		if (t0 || t1)
		{
			// self.health = 0;  // Temporarily use this variable
			game::self ().set (&qfields::health, 0.0f);
			// if (self.spawnflags & ad_MON_ZOMCRUCIFIED) self.health = self.health + ad_MON_CRUCIFIED;
			if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
			{
				game::self ().set (&qfields::health, E(G->self)->health + G->VR_ATT_DAGGER_);
			}
			// if (self.spawnflags & ad_MON_ZOMBAMBUSH) self.health = self.health + ad_MON_AMBUSH;
			if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				game::self ().set (&qfields::health, E(G->self)->health + G->TRUE_);
			}
			// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_ZOMIDHACK);
			t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			game::self ().set (&qfields::spawnflags, t0);
			// self.spawnflags = self.spawnflags + self.health;
			t0 = E(G->self)->spawnflags + E(G->self)->health;
			game::self ().set (&qfields::spawnflags, t0);
		}
		// self.mdl = "progs/mon_zombie.mdl";
	}
	game::self ().set (&qfields::mdl, game::Str (QSTR(68582, "progs/mon_zombie.mdl")));
	// self.ad_headmdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_FLESH);  // Also in world.qc
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_FLESH);
	// precache_sound ("zombie/z_idle.wav"); // Idle A
	QBUILTIN(qb::precache_sound, QSTR(53636, "zombie/z_idle.wav"));
	// precache_sound ("zombie/z_idle1.wav"); // Idle B
	QBUILTIN(qb::precache_sound, QSTR(55617, "zombie/z_idle1.wav"));
	// precache_sound ("zombie/idle_w2.wav"); // Crucified
	QBUILTIN(qb::precache_sound, QSTR(55624, "zombie/idle_w2.wav"));
	// self.ad_pain_sound = "zombie/z_pain.wav";
	game::self ().set (&qfields::ad_pain_sound, game::Str (QSTR(55620, "zombie/z_pain.wav")));
	// self.ad_pain_sound2 = "zombie/z_pain1.wav";
	game::self ().set (&qfields::ad_pain_sound2, game::Str (QSTR(55621, "zombie/z_pain1.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_pain_sound2.bits ());
	// precache_sound ("zombie/z_shot1.wav"); // Swipe sound
	QBUILTIN(qb::precache_sound, QSTR(55618, "zombie/z_shot1.wav"));
	// precache_sound ("zombie/z_fall.wav"); // Impact - floor
	QBUILTIN(qb::precache_sound, QSTR(55622, "zombie/z_fall.wav"));
	// precache_sound ("zombie/z_miss.wav"); // Impact - miss
	QBUILTIN(qb::precache_sound, QSTR(55197, "zombie/z_miss.wav"));
	// precache_sound ("zombie/z_hit.wav"); // Impact - hit
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// precache_sound ("zombie/z_gib.wav"); // Death sound
	QBUILTIN(qb::precache_sound, QSTR(55619, "zombie/z_gib.wav"));
	// self.ad_sight_sound = "zombie/z_idle.wav";
	game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(53636, "zombie/z_idle.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound.bits ());
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();    // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON;  // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_FLESHP); // Green flesh!?!
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_FLESHP);
	}
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (!self.ad_classtype) self.ad_classtype = ad_CT_MONZOMBIE;
	if (!QI(E(G->self)->ad_classtype))
	{
		game::self ().set (&qfields::ad_classtype, G->ad_CT_MONZOMBIE);
	}
	// self.ad_classgroup = ad_CG_ZOMBIE;   // One big happy zombie family!
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_ZOMBIE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI(E(G->self)->ad_exactskin))
	{
		game::self ().set (&qfields::ad_randomskin, 4.0f);
	}
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ(E(G->self)->ad_deathstring, QSTR(53425, "")))
	{
		// self.ad_deathstring = " joins the Zombies\n";
		game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(56602, " joins the Zombies\n")));
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.spawnflags & ad_MON_CRUCIFIED) ad_zombie_cruc_setup();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_zombie_cruc_setup();
		// };
		return;
	}
	// self.health = ad_HP_MONZOMBIE;    // Basic health (cannot override)
	game::self ().set (&qfields::health, G->VR_MELEE_TIPJUMP_);
	// self.ad_gibhealth = -60;     // Gib value, not used
	game::self ().set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;     // In one piece
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = ad_MONAI_ZOMBIEHGH_DAM;
	game::self ().set (&qfields::ad_pain_flinch, G->SVC_FOUNDSECRET_);
	// self.ad_steptype = ad_FS_TYPESLOW;   // Small leg
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_altsteptype = ad_FS_TYPEDRAG;   // Clubfoot
	game::self ().set (&qfields::ad_altsteptype, G->VR_ATT_DAGGER_);
	// self.ad_pain_timeout = -5;     // Always go into pain (health reset)
	game::self ().set (&qfields::ad_pain_timeout, -5.0f);
	// if (!self.ad_movespeed) self.ad_movespeed = 1;// Adjustable speed via skill level
	if (!QI(E(G->self)->ad_movespeed))
	{
		game::self ().set (&qfields::ad_movespeed, 1.0f);
	}
	// self.ad_inpain = 0;      // Zombie starts with no pain lock
	game::self ().set (&qfields::ad_inpain, 0.0f);
	// self.count = 0;       // Reset get up timer
	game::self ().set (&qfields::count, 0.0f);
	// if (self.angles_y < 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y < 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 550204, F(OFS_RETURN));
	}
	// if (self.angles_y > 360) self.angles_y = 360;
	if (E(G->self)->angles.y > 360.0f)
	{
		QSETF(G->self, fld::angles_y, 550209, 360.0f);
	}
	// self.ad_th_stand = ad_zombie_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_zombie_stand1);
	// self.ad_th_walk = ad_zombie_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_zombie_walk1);
	// self.ad_th_run = ad_zombie_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_zombie_run1);
	// self.ad_th_pain = ad_zombie_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_zombie_pain);
	// self.ad_th_die = ad_zombie_die;
	game::self ().set (&qfields::ad_th_die, G->ad_zombie_die);
	// self.ad_th_missile = ad_zombie_missile;
	game::self ().set (&qfields::ad_th_missile, G->ad_zombie_missile);
	// self.ad_th_wakeup = ad_zombie_wakeup;   // Get off floor
	game::self ().set (&qfields::ad_th_wakeup, G->ad_zombie_wakeup);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_zombie.qc:752
void ad_monster_mummy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_mummy, 15);
	int t0;
	// self.ad_classtype = ad_CT_MONMUMMY;   // Special poison zombie
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONMUMMY);
	// self.ad_exactskin = 6;      // Mouldly bandages
	game::self ().set (&qfields::ad_exactskin, 6.0f);
	// self.ad_no_liquiddmg = ad_TRUE;    // Immune to slime/lava
	game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.spawnflags  = self.spawnflags - (self.spawnflags & ad_MON_CRUCIFIED);
	t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	game::self ().set (&qfields::spawnflags, QF(t0));
	// self.ad_deathstring = " was Mummified\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(56605, " was Mummified\n")));
	// ad_monster_zombie();
	qc::ad_monster_zombie();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_zombie_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand1 ();
	QCPP_DONEG();
}
void ad_zombie_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand2 ();
	QCPP_DONEG();
}
void ad_zombie_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand3 ();
	QCPP_DONEG();
}
void ad_zombie_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand4 ();
	QCPP_DONEG();
}
void ad_zombie_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand5 ();
	QCPP_DONEG();
}
void ad_zombie_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand6 ();
	QCPP_DONEG();
}
void ad_zombie_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand7 ();
	QCPP_DONEG();
}
void ad_zombie_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand8 ();
	QCPP_DONEG();
}
void ad_zombie_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand9 ();
	QCPP_DONEG();
}
void ad_zombie_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand10 ();
	QCPP_DONEG();
}
void ad_zombie_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand11 ();
	QCPP_DONEG();
}
void ad_zombie_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand12 ();
	QCPP_DONEG();
}
void ad_zombie_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand13 ();
	QCPP_DONEG();
}
void ad_zombie_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand14 ();
	QCPP_DONEG();
}
void ad_zombie_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand15 ();
	QCPP_DONEG();
}
void ad_zombie_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk1 ();
	QCPP_DONEG();
}
void ad_zombie_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk2 ();
	QCPP_DONEG();
}
void ad_zombie_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk3 ();
	QCPP_DONEG();
}
void ad_zombie_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk4 ();
	QCPP_DONEG();
}
void ad_zombie_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk5 ();
	QCPP_DONEG();
}
void ad_zombie_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk6 ();
	QCPP_DONEG();
}
void ad_zombie_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk7 ();
	QCPP_DONEG();
}
void ad_zombie_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk8 ();
	QCPP_DONEG();
}
void ad_zombie_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk9 ();
	QCPP_DONEG();
}
void ad_zombie_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk10 ();
	QCPP_DONEG();
}
void ad_zombie_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk11 ();
	QCPP_DONEG();
}
void ad_zombie_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk12 ();
	QCPP_DONEG();
}
void ad_zombie_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk13 ();
	QCPP_DONEG();
}
void ad_zombie_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk14 ();
	QCPP_DONEG();
}
void ad_zombie_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk15 ();
	QCPP_DONEG();
}
void ad_zombie_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk16 ();
	QCPP_DONEG();
}
void ad_zombie_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk17 ();
	QCPP_DONEG();
}
void ad_zombie_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk18 ();
	QCPP_DONEG();
}
void ad_zombie_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk19 ();
	QCPP_DONEG();
}
void ad_zombie_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run1 ();
	QCPP_DONEG();
}
void ad_zombie_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run2 ();
	QCPP_DONEG();
}
void ad_zombie_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run3 ();
	QCPP_DONEG();
}
void ad_zombie_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run4 ();
	QCPP_DONEG();
}
void ad_zombie_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run5 ();
	QCPP_DONEG();
}
void ad_zombie_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run6 ();
	QCPP_DONEG();
}
void ad_zombie_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run7 ();
	QCPP_DONEG();
}
void ad_zombie_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run8 ();
	QCPP_DONEG();
}
void ad_zombie_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run9 ();
	QCPP_DONEG();
}
void ad_zombie_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run10 ();
	QCPP_DONEG();
}
void ad_zombie_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run11 ();
	QCPP_DONEG();
}
void ad_zombie_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run12 ();
	QCPP_DONEG();
}
void ad_zombie_run13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run13 ();
	QCPP_DONEG();
}
void ad_zombie_run14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run14 ();
	QCPP_DONEG();
}
void ad_zombie_run15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run15 ();
	QCPP_DONEG();
}
void ad_zombie_run16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run16 ();
	QCPP_DONEG();
}
void ad_zombie_run17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run17 ();
	QCPP_DONEG();
}
void ad_zombie_run18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run18 ();
	QCPP_DONEG();
}
void ad_ZombieThrowFlesh ()
{
	float *const qg = qcvm->globals;
	qc::ad_ZombieThrowFlesh (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_zombie_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta1 ();
	QCPP_DONEG();
}
void ad_zombie_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta2 ();
	QCPP_DONEG();
}
void ad_zombie_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta3 ();
	QCPP_DONEG();
}
void ad_zombie_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta4 ();
	QCPP_DONEG();
}
void ad_zombie_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta5 ();
	QCPP_DONEG();
}
void ad_zombie_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta6 ();
	QCPP_DONEG();
}
void ad_zombie_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta7 ();
	QCPP_DONEG();
}
void ad_zombie_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta8 ();
	QCPP_DONEG();
}
void ad_zombie_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta9 ();
	QCPP_DONEG();
}
void ad_zombie_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta10 ();
	QCPP_DONEG();
}
void ad_zombie_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta11 ();
	QCPP_DONEG();
}
void ad_zombie_atta12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta12 ();
	QCPP_DONEG();
}
void ad_zombie_atta13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta13 ();
	QCPP_DONEG();
}
void ad_zombie_attb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb1 ();
	QCPP_DONEG();
}
void ad_zombie_attb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb2 ();
	QCPP_DONEG();
}
void ad_zombie_attb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb3 ();
	QCPP_DONEG();
}
void ad_zombie_attb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb4 ();
	QCPP_DONEG();
}
void ad_zombie_attb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb5 ();
	QCPP_DONEG();
}
void ad_zombie_attb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb6 ();
	QCPP_DONEG();
}
void ad_zombie_attb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb7 ();
	QCPP_DONEG();
}
void ad_zombie_attb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb8 ();
	QCPP_DONEG();
}
void ad_zombie_attb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb9 ();
	QCPP_DONEG();
}
void ad_zombie_attb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb10 ();
	QCPP_DONEG();
}
void ad_zombie_attb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb11 ();
	QCPP_DONEG();
}
void ad_zombie_attb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb12 ();
	QCPP_DONEG();
}
void ad_zombie_attb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb13 ();
	QCPP_DONEG();
}
void ad_zombie_attb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb14 ();
	QCPP_DONEG();
}
void ad_zombie_attc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc1 ();
	QCPP_DONEG();
}
void ad_zombie_attc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc2 ();
	QCPP_DONEG();
}
void ad_zombie_attc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc3 ();
	QCPP_DONEG();
}
void ad_zombie_attc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc4 ();
	QCPP_DONEG();
}
void ad_zombie_attc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc5 ();
	QCPP_DONEG();
}
void ad_zombie_attc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc6 ();
	QCPP_DONEG();
}
void ad_zombie_attc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc7 ();
	QCPP_DONEG();
}
void ad_zombie_attc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc8 ();
	QCPP_DONEG();
}
void ad_zombie_attc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc9 ();
	QCPP_DONEG();
}
void ad_zombie_attc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc10 ();
	QCPP_DONEG();
}
void ad_zombie_attc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc11 ();
	QCPP_DONEG();
}
void ad_zombie_attc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc12 ();
	QCPP_DONEG();
}
void ad_zombie_missile ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_missile ();
	QCPP_DONEG();
}
void ad_zombie_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina1 ();
	QCPP_DONEG();
}
void ad_zombie_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina2 ();
	QCPP_DONEG();
}
void ad_zombie_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina3 ();
	QCPP_DONEG();
}
void ad_zombie_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina4 ();
	QCPP_DONEG();
}
void ad_zombie_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina5 ();
	QCPP_DONEG();
}
void ad_zombie_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina6 ();
	QCPP_DONEG();
}
void ad_zombie_paina7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina7 ();
	QCPP_DONEG();
}
void ad_zombie_paina8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina8 ();
	QCPP_DONEG();
}
void ad_zombie_paina9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina9 ();
	QCPP_DONEG();
}
void ad_zombie_paina10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina10 ();
	QCPP_DONEG();
}
void ad_zombie_paina11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina11 ();
	QCPP_DONEG();
}
void ad_zombie_paina12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina12 ();
	QCPP_DONEG();
}
void ad_zombie_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc1 ();
	QCPP_DONEG();
}
void ad_zombie_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc2 ();
	QCPP_DONEG();
}
void ad_zombie_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc3 ();
	QCPP_DONEG();
}
void ad_zombie_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc4 ();
	QCPP_DONEG();
}
void ad_zombie_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc5 ();
	QCPP_DONEG();
}
void ad_zombie_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc6 ();
	QCPP_DONEG();
}
void ad_zombie_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc7 ();
	QCPP_DONEG();
}
void ad_zombie_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc8 ();
	QCPP_DONEG();
}
void ad_zombie_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc9 ();
	QCPP_DONEG();
}
void ad_zombie_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc10 ();
	QCPP_DONEG();
}
void ad_zombie_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc11 ();
	QCPP_DONEG();
}
void ad_zombie_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc12 ();
	QCPP_DONEG();
}
void ad_zombie_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc13 ();
	QCPP_DONEG();
}
void ad_zombie_painc14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc14 ();
	QCPP_DONEG();
}
void ad_zombie_painc15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc15 ();
	QCPP_DONEG();
}
void ad_zombie_painc16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc16 ();
	QCPP_DONEG();
}
void ad_zombie_painc17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc17 ();
	QCPP_DONEG();
}
void ad_zombie_painc18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc18 ();
	QCPP_DONEG();
}
void ad_zombie_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind1 ();
	QCPP_DONEG();
}
void ad_zombie_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind2 ();
	QCPP_DONEG();
}
void ad_zombie_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind3 ();
	QCPP_DONEG();
}
void ad_zombie_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind4 ();
	QCPP_DONEG();
}
void ad_zombie_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind5 ();
	QCPP_DONEG();
}
void ad_zombie_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind6 ();
	QCPP_DONEG();
}
void ad_zombie_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind7 ();
	QCPP_DONEG();
}
void ad_zombie_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind8 ();
	QCPP_DONEG();
}
void ad_zombie_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind9 ();
	QCPP_DONEG();
}
void ad_zombie_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind10 ();
	QCPP_DONEG();
}
void ad_zombie_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind11 ();
	QCPP_DONEG();
}
void ad_zombie_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind12 ();
	QCPP_DONEG();
}
void ad_zombie_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind13 ();
	QCPP_DONEG();
}
void ad_zombie_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb1 ();
	QCPP_DONEG();
}
void ad_zombie_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb2 ();
	QCPP_DONEG();
}
void ad_zombie_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb3 ();
	QCPP_DONEG();
}
void ad_zombie_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb4 ();
	QCPP_DONEG();
}
void ad_zombie_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb5 ();
	QCPP_DONEG();
}
void ad_zombie_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb6 ();
	QCPP_DONEG();
}
void ad_zombie_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb7 ();
	QCPP_DONEG();
}
void ad_zombie_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb8 ();
	QCPP_DONEG();
}
void ad_zombie_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb9 ();
	QCPP_DONEG();
}
void ad_zombie_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb10 ();
	QCPP_DONEG();
}
void ad_zombie_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb11 ();
	QCPP_DONEG();
}
void ad_zombie_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb12 ();
	QCPP_DONEG();
}
void ad_zombie_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb13 ();
	QCPP_DONEG();
}
void ad_zombie_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb14 ();
	QCPP_DONEG();
}
void ad_zombie_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb15 ();
	QCPP_DONEG();
}
void ad_zombie_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb16 ();
	QCPP_DONEG();
}
void ad_zombie_painb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb17 ();
	QCPP_DONEG();
}
void ad_zombie_painb18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb18 ();
	QCPP_DONEG();
}
void ad_zombie_painb19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb19 ();
	QCPP_DONEG();
}
void ad_zombie_painb20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb20 ();
	QCPP_DONEG();
}
void ad_zombie_painb21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb21 ();
	QCPP_DONEG();
}
void ad_zombie_painb22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb22 ();
	QCPP_DONEG();
}
void ad_zombie_painb23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb23 ();
	QCPP_DONEG();
}
void ad_zombie_painb24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb24 ();
	QCPP_DONEG();
}
void ad_zombie_painb25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb25 ();
	QCPP_DONEG();
}
void ad_zombie_painb26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb26 ();
	QCPP_DONEG();
}
void ad_zombie_painb27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb27 ();
	QCPP_DONEG();
}
void ad_zombie_painb28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb28 ();
	QCPP_DONEG();
}
void ad_zombie_paine1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine1 ();
	QCPP_DONEG();
}
void ad_zombie_paine2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine2 ();
	QCPP_DONEG();
}
void ad_zombie_paine3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine3 ();
	QCPP_DONEG();
}
void ad_zombie_paine4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine4 ();
	QCPP_DONEG();
}
void ad_zombie_paine5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine5 ();
	QCPP_DONEG();
}
void ad_zombie_paine6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine6 ();
	QCPP_DONEG();
}
void ad_zombie_paine7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine7 ();
	QCPP_DONEG();
}
void ad_zombie_paine8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine8 ();
	QCPP_DONEG();
}
void ad_zombie_paine9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine9 ();
	QCPP_DONEG();
}
void ad_zombie_paine10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine10 ();
	QCPP_DONEG();
}
void ad_zombie_paine11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine11 ();
	QCPP_DONEG();
}
void ad_zombie_paine12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine12 ();
	QCPP_DONEG();
}
void ad_zombie_paine13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine13 ();
	QCPP_DONEG();
}
void ad_zombie_paine14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine14 ();
	QCPP_DONEG();
}
void ad_zombie_paine15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine15 ();
	QCPP_DONEG();
}
void ad_zombie_paine16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine16 ();
	QCPP_DONEG();
}
void ad_zombie_paine17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine17 ();
	QCPP_DONEG();
}
void ad_zombie_paine18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine18 ();
	QCPP_DONEG();
}
void ad_zombie_paine19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine19 ();
	QCPP_DONEG();
}
void ad_zombie_paine20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine20 ();
	QCPP_DONEG();
}
void ad_zombie_paine21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine21 ();
	QCPP_DONEG();
}
void ad_zombie_paine22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine22 ();
	QCPP_DONEG();
}
void ad_zombie_paine23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine23 ();
	QCPP_DONEG();
}
void ad_zombie_paine24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine24 ();
	QCPP_DONEG();
}
void ad_zombie_paine25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine25 ();
	QCPP_DONEG();
}
void ad_zombie_paine26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine26 ();
	QCPP_DONEG();
}
void ad_zombie_paine27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine27 ();
	QCPP_DONEG();
}
void ad_zombie_paine28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine28 ();
	QCPP_DONEG();
}
void ad_zombie_paine29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine29 ();
	QCPP_DONEG();
}
void ad_zombie_paine30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine30 ();
	QCPP_DONEG();
}
void ad_zombie_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_zombie_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_wakeup ();
	QCPP_DONEG();
}
void ad_zombie_onground ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_onground (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_zombie_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_sound (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_zombie_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_die ();
	QCPP_DONEG();
}
void ad_zombie_cruc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc1 ();
	QCPP_DONEG();
}
void ad_zombie_cruc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc2 ();
	QCPP_DONEG();
}
void ad_zombie_cruc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc3 ();
	QCPP_DONEG();
}
void ad_zombie_cruc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc4 ();
	QCPP_DONEG();
}
void ad_zombie_cruc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc5 ();
	QCPP_DONEG();
}
void ad_zombie_cruc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc6 ();
	QCPP_DONEG();
}
void ad_zombie_cruc_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_zombie_cruc_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc_spawn ();
	QCPP_DONEG();
}
void ad_zombie_cruc_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc_setup ();
	QCPP_DONEG();
}
void ad_monster_zombie ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_zombie ();
	QCPP_DONEG();
}
void ad_monster_mummy ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_mummy ();
	QCPP_DONEG();
}
} // namespace qct
