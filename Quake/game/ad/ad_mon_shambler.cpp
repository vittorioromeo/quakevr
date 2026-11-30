// ad_mon_shambler.cpp -- the game code of QuakeC's ad/ad_mon_shambler.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_shambler.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_shambler.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_sham_stand1 = 12452;
constexpr int ad_sham_stand2 = 12453;
constexpr int ad_sham_stand3 = 12454;
constexpr int ad_sham_stand4 = 12455;
constexpr int ad_sham_stand5 = 12456;
constexpr int ad_sham_stand6 = 12457;
constexpr int ad_sham_stand7 = 12458;
constexpr int ad_sham_stand8 = 12459;
constexpr int ad_sham_stand9 = 12460;
constexpr int ad_sham_stand10 = 12461;
constexpr int ad_sham_stand11 = 12462;
constexpr int ad_sham_stand12 = 12463;
constexpr int ad_sham_stand13 = 12464;
constexpr int ad_sham_stand14 = 12465;
constexpr int ad_sham_stand15 = 12466;
constexpr int ad_sham_stand16 = 12467;
constexpr int ad_sham_stand17 = 12468;
constexpr int ad_sham_walk1 = 12469;
constexpr int ad_sham_walk2 = 12470;
constexpr int ad_sham_walk3 = 12471;
constexpr int ad_sham_walk4 = 12472;
constexpr int ad_sham_walk5 = 12473;
constexpr int ad_sham_walk6 = 12474;
constexpr int ad_sham_walk7 = 12475;
constexpr int ad_sham_walk8 = 12476;
constexpr int ad_sham_walk9 = 12477;
constexpr int ad_sham_walk10 = 12478;
constexpr int ad_sham_walk11 = 12479;
constexpr int ad_sham_walk12 = 12480;
constexpr int ad_sham_run1 = 12481;
constexpr int ad_sham_run2 = 12482;
constexpr int ad_sham_run3 = 12483;
constexpr int ad_sham_run4 = 12484;
constexpr int ad_sham_run5 = 12485;
constexpr int ad_sham_run6 = 12486;
constexpr int ad_sham_meleeattack = 12487;
constexpr int ad_sham_smash1 = 12488;
constexpr int ad_sham_smash2 = 12489;
constexpr int ad_sham_smash3 = 12490;
constexpr int ad_sham_smash4 = 12491;
constexpr int ad_sham_smash5 = 12492;
constexpr int ad_sham_smash6 = 12493;
constexpr int ad_sham_smash7 = 12494;
constexpr int ad_sham_smash8 = 12495;
constexpr int ad_sham_smash9 = 12496;
constexpr int ad_sham_smash10 = 12497;
constexpr int ad_sham_smash11 = 12498;
constexpr int ad_sham_smash12 = 12499;
constexpr int ad_sham_swingl1 = 12500;
constexpr int ad_sham_swingl2 = 12501;
constexpr int ad_sham_swingl3 = 12502;
constexpr int ad_sham_swingl4 = 12503;
constexpr int ad_sham_swingl5 = 12504;
constexpr int ad_sham_swingl6 = 12505;
constexpr int ad_sham_swingl7 = 12506;
constexpr int ad_sham_swingl8 = 12507;
constexpr int ad_sham_swingl9 = 12508;
constexpr int ad_sham_swingr1 = 12509;
constexpr int ad_sham_swingr2 = 12510;
constexpr int ad_sham_swingr3 = 12511;
constexpr int ad_sham_swingr4 = 12512;
constexpr int ad_sham_swingr5 = 12513;
constexpr int ad_sham_swingr6 = 12514;
constexpr int ad_sham_swingr7 = 12515;
constexpr int ad_sham_swingr8 = 12516;
constexpr int ad_sham_swingr9 = 12517;
constexpr int ad_sham_melee = 12518;
constexpr int ad_sham_create_attachment = 12519;
constexpr int ad_sham_reset_attachment = 12520;
constexpr int ad_sham_setup_attachment = 12521;
constexpr int ad_sham_remove_attachment = 12522;
constexpr int ad_sham_lightning = 12523;
constexpr int ad_sham_casting = 12525;
constexpr int ad_sham_magic1 = 12526;
constexpr int ad_sham_magic2 = 12527;
constexpr int ad_sham_magic3 = 12528;
constexpr int ad_sham_magic3b = 12529;
constexpr int ad_sham_magic4 = 12530;
constexpr int ad_sham_magic5 = 12531;
constexpr int ad_sham_magic6 = 12532;
constexpr int ad_sham_magic9 = 12533;
constexpr int ad_sham_magic10 = 12534;
constexpr int ad_sham_magic11 = 12535;
constexpr int ad_sham_magic12 = 12536;
constexpr int ad_sham_pain1 = 12537;
constexpr int ad_sham_pain2 = 12538;
constexpr int ad_sham_pain3 = 12539;
constexpr int ad_sham_pain4 = 12540;
constexpr int ad_sham_pain5 = 12541;
constexpr int ad_sham_pain6 = 12542;
constexpr int ad_sham_pain = 12543;
constexpr int ad_sham_death1 = 12544;
constexpr int ad_sham_death2 = 12545;
constexpr int ad_sham_death3 = 12546;
constexpr int ad_sham_death4 = 12547;
constexpr int ad_sham_death5 = 12548;
constexpr int ad_sham_death6 = 12549;
constexpr int ad_sham_death7 = 12550;
constexpr int ad_sham_death8 = 12551;
constexpr int ad_sham_death9 = 12552;
constexpr int ad_sham_death10 = 12553;
constexpr int ad_sham_death11 = 12554;
constexpr int ad_sham_die = 12555;
constexpr int ad_sham_wakeup1 = 12556;
constexpr int ad_sham_wakeup2 = 12557;
constexpr int ad_sham_wakeup3 = 12558;
constexpr int ad_sham_wakeup4 = 12559;
constexpr int ad_sham_wakeup5 = 12560;
constexpr int ad_monster_shambler = 12561;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_shambler.qc:42
void ad_sham_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand1, 2);
	// void() ad_sham_stand1 =[ $stand1, ad_sham_stand2 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_sham_stand2);
	QCPP_CALL(545351, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:43
void ad_sham_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand2, 2);
	// void() ad_sham_stand2 =[ $stand2, ad_sham_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_sham_stand3);
	QCPP_CALL(545354, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:44
void ad_sham_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand3, 2);
	// void() ad_sham_stand3 =[ $stand3, ad_sham_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_sham_stand4);
	QCPP_CALL(545357, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:45
void ad_sham_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand4, 2);
	// void() ad_sham_stand4 =[ $stand4, ad_sham_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_sham_stand5);
	QCPP_CALL(545360, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:46
void ad_sham_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand5, 2);
	// void() ad_sham_stand5 =[ $stand5, ad_sham_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_sham_stand6);
	QCPP_CALL(545363, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:47
void ad_sham_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand6, 2);
	// void() ad_sham_stand6 =[ $stand6, ad_sham_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_sham_stand7);
	QCPP_CALL(545366, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:48
void ad_sham_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand7, 2);
	// void() ad_sham_stand7 =[ $stand7, ad_sham_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_sham_stand8);
	QCPP_CALL(545369, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:49
void ad_sham_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand8, 2);
	// void() ad_sham_stand8 =[ $stand8, ad_sham_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_sham_stand9);
	QCPP_CALL(545372, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:50
void ad_sham_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand9, 2);
	// void() ad_sham_stand9 =[ $stand9, ad_sham_stand10] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_sham_stand10);
	QCPP_CALL(545375, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:51
void ad_sham_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand10, 2);
	// void() ad_sham_stand10 =[ $stand10, ad_sham_stand11] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_sham_stand11);
	QCPP_CALL(545378, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:52
void ad_sham_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand11, 2);
	// void() ad_sham_stand11 =[ $stand11, ad_sham_stand12] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_sham_stand12);
	QCPP_CALL(545381, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:53
void ad_sham_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand12, 2);
	// void() ad_sham_stand12 =[ $stand12, ad_sham_stand13] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_sham_stand13);
	QCPP_CALL(545384, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:54
void ad_sham_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand13, 2);
	// void() ad_sham_stand13 =[ $stand13, ad_sham_stand14] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_sham_stand14);
	QCPP_CALL(545387, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:55
void ad_sham_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand14, 2);
	// void() ad_sham_stand14 =[ $stand14, ad_sham_stand15] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_sham_stand15);
	QCPP_CALL(545390, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:56
void ad_sham_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand15, 2);
	// void() ad_sham_stand15 =[ $stand15, ad_sham_stand16] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_sham_stand16);
	QCPP_CALL(545393, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:57
void ad_sham_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand16, 2);
	// void() ad_sham_stand16 =[ $stand16, ad_sham_stand17] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_sham_stand17);
	QCPP_CALL(545396, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:58
void ad_sham_stand17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_stand17, 2);
	// void() ad_sham_stand17 =[ $stand17, ad_sham_stand1 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_sham_stand1);
	QCPP_CALL(545399, 0, qct::ad_ai_stand);
}

// ad/ad_mon_shambler.qc:61
void ad_sham_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk1, 2);
	// void() ad_sham_walk1 =[ $walk1, ad_sham_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(10);};
	QCPP_STATE(17.0f, G->ad_sham_walk2);
	QCPP_CALL(545402, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(545404, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:62
void ad_sham_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk2, 3);
	// void() ad_sham_walk2 =[ $walk2, ad_sham_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(9);};
	QCPP_STATE(18.0f, G->ad_sham_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545408, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(545410, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:63
void ad_sham_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk3, 3);
	// void() ad_sham_walk3 =[ $walk3, ad_sham_walk4 ] {ad_ai_walk(9);};
	QCPP_STATE(19.0f, G->ad_sham_walk4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(545414, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:64
void ad_sham_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk4, 3);
	// void() ad_sham_walk4 =[ $walk4, ad_sham_walk5 ] {ad_ai_walk(5);};
	QCPP_STATE(20.0f, G->ad_sham_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545418, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:65
void ad_sham_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk5, 3);
	// void() ad_sham_walk5 =[ $walk5, ad_sham_walk6 ] {ad_ai_walk(6);};
	QCPP_STATE(21.0f, G->ad_sham_walk6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545422, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:66
void ad_sham_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk6, 3);
	// void() ad_sham_walk6 =[ $walk6, ad_sham_walk7 ] {ad_ai_walk(12);};
	QCPP_STATE(22.0f, G->ad_sham_walk7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(545426, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:67
void ad_sham_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk7, 3);
	// void() ad_sham_walk7 =[ $walk7, ad_sham_walk8 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(23.0f, G->ad_sham_walk8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545430, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(545432, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:68
void ad_sham_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk8, 3);
	// void() ad_sham_walk8 =[ $walk8, ad_sham_walk9 ] {ad_ai_walk(3);};
	QCPP_STATE(24.0f, G->ad_sham_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545436, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:69
void ad_sham_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk9, 3);
	// void() ad_sham_walk9 =[ $walk9, ad_sham_walk10] {ad_ai_walk(13);};
	QCPP_STATE(25.0f, G->ad_sham_walk10);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(545440, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:70
void ad_sham_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk10, 3);
	// void() ad_sham_walk10 =[ $walk10, ad_sham_walk11] {ad_ai_walk(9);};
	QCPP_STATE(26.0f, G->ad_sham_walk11);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(545444, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:71
void ad_sham_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk11, 3);
	// void() ad_sham_walk11 =[ $walk11, ad_sham_walk12] {ad_ai_walk(7);};
	QCPP_STATE(27.0f, G->ad_sham_walk12);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545448, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:72
void ad_sham_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_walk12, 3);
	// void() ad_sham_walk12 =[ $walk12, ad_sham_walk1 ] {ad_ai_walk(7);};
	QCPP_STATE(28.0f, G->ad_sham_walk1);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545452, 1, qct::ad_ai_walk);
}

// ad/ad_mon_shambler.qc:75
void ad_sham_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_run1, 2);
	// void() ad_sham_run1 =[ $run1, ad_sham_run2 ] {
	QCPP_STATE(29.0f, G->ad_sham_run2);
	// ad_sham_reset_attachment();
	QCPP_CALL(545455, 0, qct::ad_sham_reset_attachment);
	// ad_monster_idle_sound();
	QCPP_CALL(545456, 0, qct::ad_monster_idle_sound);
	// ad_ai_run(20);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(545458, 1, qct::ad_ai_run);
	// };
}

// ad/ad_mon_shambler.qc:83
void ad_sham_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_run2, 3);
	// void() ad_sham_run2 =[ $run2, ad_sham_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	QCPP_STATE(30.0f, G->ad_sham_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545462, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(545464, 1, qct::ad_ai_run);
}

// ad/ad_mon_shambler.qc:84
void ad_sham_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_run3, 3);
	// void() ad_sham_run3 =[ $run3, ad_sham_run4 ] {ad_ai_run(20);};
	QCPP_STATE(31.0f, G->ad_sham_run4);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(545468, 1, qct::ad_ai_run);
}

// ad/ad_mon_shambler.qc:85
void ad_sham_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_run4, 3);
	// void() ad_sham_run4 =[ $run4, ad_sham_run5 ] {ad_ai_run(20);};
	QCPP_STATE(32.0f, G->ad_sham_run5);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(545472, 1, qct::ad_ai_run);
}

// ad/ad_mon_shambler.qc:86
void ad_sham_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_run5, 3);
	// void() ad_sham_run5 =[ $run5, ad_sham_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	QCPP_STATE(33.0f, G->ad_sham_run6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545476, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(545478, 1, qct::ad_ai_run);
}

// ad/ad_mon_shambler.qc:87
void ad_sham_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_run6, 3);
	// void() ad_sham_run6 =[ $run6, ad_sham_run1 ] {ad_ai_run(20);};
	QCPP_STATE(34.0f, G->ad_sham_run1);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(545482, 1, qct::ad_ai_run);
}

// ad/ad_mon_shambler.qc:99
void ad_sham_meleeattack (float ad_melee_attack, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_meleeattack, 2);
	float ad_ldmg, ad_dmg_multiplier;
	int t0;
	// if (!self.enemy) return;     // Something to fight?
	if (!E(G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;    // Shambler alive?
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_damagebreakable(40);      // Damage any breakables
	qc::ad_ai_damagebreakable(40.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESHAM, ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE)) return;// Too far away // AD support: reach and melee arc 
	F(OFS_RETURN) = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI(qc::VR_MeleeBlow(F(OFS_RETURN), float(ad_side != 0.0f), G->cVR_OffHand));
	if (!t0)
	{
		return;
	}
	// ad_dmg_multiplier = 1;
	ad_dmg_multiplier = 1.0f;
	// if (ad_melee_attack == ad_SHAM_MSMASH) ad_ai_charge(0);  // Stationary attack
	if (ad_melee_attack == G->TRUE_)
	{
		qc::ad_ai_charge(0.0f);
		// else if (ad_melee_attack == ad_SHAM_MCLAW) ad_ai_charge(10); // Swing forward
	}
	else if (ad_melee_attack == G->VR_ATT_DAGGER_)
	{
		qc::ad_ai_charge(10.0f);
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI(qc::ad_CanDamage(QI(E(G->self)->enemy.bits ()), G->self.ofs ()));
	if (!t0)
	{
		return;
	}
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
	}
	// if (ad_melee_attack == ad_SHAM_MSMASH) {
	if (ad_melee_attack == G->TRUE_)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_meleehitsound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_meleehitsound.bits ()), 1.0f, G->TRUE_);
		// if (self.enemy.flags & ad_FL_MONSTER) ad_dmg_multiplier = ad_dmg_multiplier * 2;
		if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			ad_dmg_multiplier = ad_dmg_multiplier * 2.0f;
		}
		// ad_ldmg = (random() + random() + random()) * (40*ad_dmg_multiplier);
		t0 = QI(qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		ad_ldmg = QF(t0) * (40.0f * ad_dmg_multiplier);
		// if (ad_ldmg < 1) ad_ldmg = 1;
		if (ad_ldmg < 1.0f)
		{
			ad_ldmg = 1.0f;
		}
		// if (self.enemy.health < ad_ldmg) ad_ldmg = ad_ldmg*3;
		if (E(E(G->self)->enemy)->health < ad_ldmg)
		{
			ad_ldmg = ad_ldmg * 3.0f;
		}
		// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
		qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = QI(qc::ad_crandom() * 100.0f);
		qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), QF(t0));
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = QI(qc::ad_crandom() * 100.0f);
		qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), QF(t0));
		// };
		return;
	}
	// else if (ad_melee_attack == ad_SHAM_MCLAW) {
	if (ad_melee_attack == G->VR_ATT_DAGGER_)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_meleehitsound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_meleehitsound.bits ()), 1.0f, G->TRUE_);
		// ad_ldmg = (random() + random() + random()) * 20;
		t0 = QI(qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		ad_ldmg = QF(t0) * 20.0f;
		// if (ad_ldmg < 1) ad_ldmg = 1;
		if (ad_ldmg < 1.0f)
		{
			ad_ldmg = 1.0f;
		}
		// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
		qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
		// ad_SpawnMeatSpray (self, self.enemy, ad_side);
		qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_side);
	}
	// };
}

// ad/ad_mon_shambler.qc:148
void ad_sham_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash1, 7);
	// void() ad_sham_smash1     =[      $smash1,       ad_sham_smash2    ] {
	QCPP_STATE(35.0f, G->ad_sham_smash2);
	// sound (self, ad_CHAN_VOICE, "shambler/melee1.wav", 1, ad_ATTN_NORM); ad_ai_charge(2);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55601, "shambler/melee1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(545609, 5, qct::sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(545611, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:150
void ad_sham_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash2, 3);
	// void() ad_sham_smash2     =[      $smash2,       ad_sham_smash3    ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(6);};
	QCPP_STATE(36.0f, G->ad_sham_smash3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545615, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545617, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:151
void ad_sham_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash3, 3);
	// void() ad_sham_smash3     =[      $smash3,       ad_sham_smash4    ] {ad_ai_charge(6);};
	QCPP_STATE(37.0f, G->ad_sham_smash4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545621, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:152
void ad_sham_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash4, 3);
	// void() ad_sham_smash4     =[      $smash4,       ad_sham_smash5    ] {ad_ai_charge(5);};
	QCPP_STATE(38.0f, G->ad_sham_smash5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545625, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:153
void ad_sham_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash5, 3);
	// void() ad_sham_smash5     =[      $smash5,       ad_sham_smash6    ] {ad_ai_charge(4);};
	QCPP_STATE(39.0f, G->ad_sham_smash6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(545629, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:154
void ad_sham_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash6, 3);
	// void() ad_sham_smash6     =[      $smash6,       ad_sham_smash7    ] {ad_ai_charge(1);};
	QCPP_STATE(40.0f, G->ad_sham_smash7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(545633, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:155
void ad_sham_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash7, 3);
	// void() ad_sham_smash7     =[      $smash7,       ad_sham_smash8    ] {ad_ai_charge(0);};
	QCPP_STATE(41.0f, G->ad_sham_smash8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(545637, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:156
void ad_sham_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash8, 3);
	// void() ad_sham_smash8     =[      $smash8,       ad_sham_smash9    ] {ad_ai_charge(0);};
	QCPP_STATE(42.0f, G->ad_sham_smash9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(545641, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:157
void ad_sham_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash9, 3);
	// void() ad_sham_smash9     =[      $smash9,       ad_sham_smash10   ] {ad_ai_charge(0);};
	QCPP_STATE(43.0f, G->ad_sham_smash10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(545645, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:158
void ad_sham_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash10, 4);
	// void() ad_sham_smash10    =[      $smash10,      ad_sham_smash11   ] {ad_sham_meleeattack(ad_SHAM_MSMASH,0);};
	QCPP_STATE(44.0f, G->ad_sham_smash11);
	F(OFS_PARM0) = G->TRUE_;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(545650, 2, qct::ad_sham_meleeattack);
}

// ad/ad_mon_shambler.qc:159
void ad_sham_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash11, 3);
	// void() ad_sham_smash11    =[      $smash11,      ad_sham_smash12   ] {ad_ai_charge(5);};
	QCPP_STATE(45.0f, G->ad_sham_smash12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545654, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:160
void ad_sham_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_smash12, 3);
	// void() ad_sham_smash12    =[      $smash12,      ad_sham_run1    ] {ad_ai_charge(4);};
	QCPP_STATE(46.0f, G->ad_sham_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(545658, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:163
void ad_sham_swingl1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingl1, 7);
	// void() ad_sham_swingl1 =[      $swingl1,      ad_sham_swingl2   ] {
	QCPP_STATE(56.0f, G->ad_sham_swingl2);
	// sound (self, ad_CHAN_VOICE, "shambler/melee2.wav", 1, ad_ATTN_NORM); ad_ai_charge(5);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55602, "shambler/melee2.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(545666, 5, qct::sound);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545668, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:165
void ad_sham_swingl2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingl2, 3);
	// void() ad_sham_swingl2 =[      $swingl2,      ad_sham_swingl3   ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3);};
	QCPP_STATE(57.0f, G->ad_sham_swingl3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545672, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545674, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:166
void ad_sham_swingl3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingl3, 3);
	// void() ad_sham_swingl3 =[      $swingl3,      ad_sham_swingl4   ] {ad_ai_charge(7);};
	QCPP_STATE(58.0f, G->ad_sham_swingl4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545678, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:167
void ad_sham_swingl4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingl4, 3);
	// void() ad_sham_swingl4 =[      $swingl4,      ad_sham_swingl5   ] {ad_ai_charge(3);};
	QCPP_STATE(59.0f, G->ad_sham_swingl5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545682, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:168
void ad_sham_swingl5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingl5, 3);
	// void() ad_sham_swingl5 =[      $swingl5,      ad_sham_swingl6   ] {ad_ai_charge(7);};
	QCPP_STATE(60.0f, G->ad_sham_swingl6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545686, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:169
void ad_sham_swingl6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingl6, 3);
	// void() ad_sham_swingl6 =[      $swingl6,      ad_sham_swingl7   ] {ad_ai_charge(9);};
	QCPP_STATE(61.0f, G->ad_sham_swingl7);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(545690, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:170
void ad_sham_swingl7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingl7, 3);
	// void() ad_sham_swingl7 =[      $swingl7,      ad_sham_swingl8   ] {ad_ai_charge(5); ad_sham_meleeattack(ad_SHAM_MCLAW,250);};
	QCPP_STATE(62.0f, G->ad_sham_swingl8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545694, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = 250.0f;
	QCPP_CALL(545697, 2, qct::ad_sham_meleeattack);
}

// ad/ad_mon_shambler.qc:171
void ad_sham_swingl8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingl8, 3);
	// void() ad_sham_swingl8 =[      $swingl8,      ad_sham_swingl9   ] {ad_ai_charge(4);};
	QCPP_STATE(63.0f, G->ad_sham_swingl9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(545701, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:172
void ad_sham_swingl9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingl9, 3);
	const Ent self = game::self ();
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// void() ad_sham_swingl9 =[      $swingl9,      ad_sham_run1  ] { ad_ai_charge(8);
	QCPP_STATE(64.0f, G->ad_sham_run1);
	qc::ad_ai_charge(8.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESHAM, ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// if (self.enemy && self.enemy.health > 1) {
		t0 = self->enemy.bits ();
		if (QI(t0))
		{
			t1 = QI(E(self->enemy)->health > 1.0f);
		}
		if (t0 && QF(t1))
		{
			// if (self.enemy.ad_classgroup == ad_CG_ZOMBIE) self.think = ad_sham_smash1;
			if (E(self->enemy)->ad_classgroup == G->ad_CG_ZOMBIE)
			{
				self.set (&qfields::think, G->ad_sham_smash1);
				// };
				return;
			}
			// else self.think = ad_sham_swingr1;
			self.set (&qfields::think, G->ad_sham_swingr1);
		}
		// };
	}
}

// ad/ad_mon_shambler.qc:183
void ad_sham_swingr1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingr1, 7);
	// void() ad_sham_swingr1 =[      $swingr1,      ad_sham_swingr2   ] {
	QCPP_STATE(47.0f, G->ad_sham_swingr2);
	// sound (self, ad_CHAN_VOICE, "shambler/melee1.wav", 1, ad_ATTN_NORM); ad_ai_charge(1);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55601, "shambler/melee1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(545734, 5, qct::sound);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(545736, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:185
void ad_sham_swingr2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingr2, 3);
	// void() ad_sham_swingr2 =[      $swingr2,      ad_sham_swingr3   ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(8);};
	QCPP_STATE(48.0f, G->ad_sham_swingr3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545740, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(545742, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:186
void ad_sham_swingr3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingr3, 3);
	// void() ad_sham_swingr3 =[      $swingr3,      ad_sham_swingr4   ] {ad_ai_charge(14);};
	QCPP_STATE(49.0f, G->ad_sham_swingr4);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(545746, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:187
void ad_sham_swingr4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingr4, 3);
	// void() ad_sham_swingr4 =[      $swingr4,      ad_sham_swingr5   ] {ad_ai_charge(7);};
	QCPP_STATE(50.0f, G->ad_sham_swingr5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545750, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:188
void ad_sham_swingr5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingr5, 3);
	// void() ad_sham_swingr5 =[      $swingr5,      ad_sham_swingr6   ] {ad_ai_charge(3);};
	QCPP_STATE(51.0f, G->ad_sham_swingr6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545754, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:189
void ad_sham_swingr6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingr6, 3);
	// void() ad_sham_swingr6 =[      $swingr6,      ad_sham_swingr7   ] {ad_ai_charge(6);};
	QCPP_STATE(52.0f, G->ad_sham_swingr7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545758, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:190
void ad_sham_swingr7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingr7, 3);
	// void() ad_sham_swingr7 =[      $swingr7,      ad_sham_swingr8   ] {ad_ai_charge(6); ad_sham_meleeattack(ad_SHAM_MCLAW,-250);};
	QCPP_STATE(53.0f, G->ad_sham_swingr8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545762, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = -250.0f;
	QCPP_CALL(545765, 2, qct::ad_sham_meleeattack);
}

// ad/ad_mon_shambler.qc:191
void ad_sham_swingr8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingr8, 3);
	// void() ad_sham_swingr8 =[      $swingr8,      ad_sham_swingr9   ] {ad_ai_charge(3);};
	QCPP_STATE(54.0f, G->ad_sham_swingr9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545769, 1, qct::ad_ai_charge);
}

// ad/ad_mon_shambler.qc:192
void ad_sham_swingr9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_swingr9, 3);
	const Ent self = game::self ();
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// void() ad_sham_swingr9 =[      $swingr9,      ad_sham_run1  ] { ad_ai_charge(10);
	QCPP_STATE(55.0f, G->ad_sham_run1);
	qc::ad_ai_charge(10.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESHAM, ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// if (self.enemy && self.enemy.health > 1) {
		t0 = self->enemy.bits ();
		if (QI(t0))
		{
			t1 = QI(E(self->enemy)->health > 1.0f);
		}
		if (t0 && QF(t1))
		{
			// if (self.enemy.ad_classgroup == ad_CG_ZOMBIE) self.think = ad_sham_smash1;
			if (E(self->enemy)->ad_classgroup == G->ad_CG_ZOMBIE)
			{
				self.set (&qfields::think, G->ad_sham_smash1);
				// };
				return;
			}
			// else self.think = ad_sham_swingl1;
			self.set (&qfields::think, G->ad_sham_swingl1);
		}
		// };
	}
}

// ad/ad_mon_shambler.qc:204
void ad_sham_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_melee, 1);
	const Ent self = game::self ();
	float t1;
	int t0;
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment();
	// if (self.enemy.flags & ad_FL_MONSTER && self.enemy.health < 40) ad_sham_smash1 ();
	t0 = QI((float)((int)E(self->enemy)->flags & (int)G->FL_MONSTER_));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = E(self->enemy)->health < 40.0f;
	}
	if (QF(t0) && t1)
	{
		qc::ad_sham_smash1();
		// };
		return;
	}
	// self.ad_meleeattack = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::ad_meleeattack, F(OFS_RETURN));
	// if (self.ad_meleeattack > 0.6 || self.health == self.max_health) ad_sham_smash1 ();
	t0 = QI(self->ad_meleeattack > 0.600000024f);
	if (!t0)
	{
		t1 = self->health == self->max_health;
	}
	if (QF(t0) || t1)
	{
		qc::ad_sham_smash1();
		// };
		return;
	}
	// else if (self.ad_meleeattack > 0.3) ad_sham_swingr1 ();
	if (self->ad_meleeattack > 0.300000012f)
	{
		qc::ad_sham_swingr1();
		// };
		return;
	}
	// else ad_sham_swingl1 ();
	qc::ad_sham_swingl1();
	// };
}

// ad/ad_mon_shambler.qc:222
void ad_sham_create_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_create_attachment, 2);
	const Ent self = game::self ();
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		Ent (self->ad_attachment).set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.alpha = 0.85;
		Ent (self->ad_attachment).set (&qfields::alpha, 0.850000024f);
		// self.ad_attachment.state = ad_FALSE;
		Ent (self->ad_attachment).set (&qfields::state, 0.0f);
	}
	// };
}

// ad/ad_mon_shambler.qc:235
void ad_sham_reset_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_reset_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// if (self.ad_attachment.state) {
		if (E(self->ad_attachment)->state != 0.0f)
		{
			// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
			Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
			// self.ad_attachment.solid = ad_SOLID_NOT;
			Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
			// self.ad_attachment.frame = 0;
			Ent (self->ad_attachment).set (&qfields::frame, 0.0f);
			// self.ad_attachment.skin = 0;
			Ent (self->ad_attachment).set (&qfields::skin, 0.0f);
			// setmodel(self.ad_attachment, "");
			QBUILTIN(qb::setmodel, self->ad_attachment.bits (), QSTR(53425, ""));
			// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// setorigin(self.ad_attachment, self.origin);
			QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
			// self.ad_attachment.angles = self.angles;
			Ent (self->ad_attachment).set (&qfields::angles, self->angles);
			// self.ad_attachment.state = ad_FALSE;
			Ent (self->ad_attachment).set (&qfields::state, 0.0f);
		}
		// };
	}
}

// ad/ad_mon_shambler.qc:255
void ad_sham_setup_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_setup_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
		// setmodel(self.ad_attachment, ad_MODEL_PROJ_SHAMLIT);
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), G->ad_MODEL_PROJ_SHAMLIT);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.state = ad_TRUE;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
	}
	// };
}

// ad/ad_mon_shambler.qc:267
void ad_sham_remove_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_remove_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.state = ad_FALSE;
		Ent (self->ad_attachment).set (&qfields::state, 0.0f);
		// self.ad_attachment.think = ad_SUB_Remove;
		Ent (self->ad_attachment).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_shambler.qc:279
void ad_sham_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_lightning, 3);
	float t3;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_sham_lightning, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t3 = qc::VR_AimCone_Wait(G->ad_sham_lightning.num (), G->TRUE_) != 0.0f;
	if (QI(t3))
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_face ();
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_dir = self.enemy.origin + '0 0 16' - ad_org;
	ad_dir = (E(E(G->self)->enemy)->origin + glm::vec3(0.0f, 0.0f, 16.0f)) - ad_org;
	// ad_dir = normalize (ad_dir);
	ad_dir = qbi::normalize(ad_dir);
	// if (self.ad_attack_sniper == ad_TRUE)
	if (E(G->self)->ad_attack_sniper == G->TRUE_)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(E(G->self)->enemy.bits ()), G->cVR_OffHand);
		game::self ().set (&qfields::ad_enemydist, F(OFS_RETURN));
		// else self.ad_enemydist = ad_MONAI_SHAMRANGE;
	}
	else
	{
		game::self ().set (&qfields::ad_enemydist, G->VR_TRAILER_CLEAN_RADIUS_);
		// traceline (ad_org, self.origin + ad_dir*self.ad_enemydist, ad_TRUE, self);
	}
	QBUILTIN(qb::traceline, ad_org, E(G->self)->origin + (ad_dir * E(G->self)->ad_enemydist), G->TRUE_, G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING1);
	qc::WriteByte(G->cVR_OffHand, G->AID_LAVA_NAILS_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	qc::WriteCoord(G->cVR_OffHand, ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord(G->cVR_OffHand, ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord(G->cVR_OffHand, ad_org.z);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
	qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.x);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
	qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.y);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
	qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.z);
	// if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE)) {
	t3 = qc::ad_ai_foundbreakable(G->self.ofs (), G->trace_ent.ofs (), G->cVR_OffHand) != 0.0f;
	if (QI(t3))
	{
		// ad_T_Damage (trace_ent, self, self, 80, ad_DAMARMOR);
		qc::ad_T_Damage(G->trace_ent.ofs (), G->self.ofs (), G->self.ofs (), 80.0f, G->TRUE_);
		// };
		return;
	}
	// else ad_LightningDamage (ad_org, trace_endpos, self, 10);
	qc::ad_LightningDamage(ad_org, G->trace_endpos, G->self.ofs (), 10.0f);
	// };
}

// ad/ad_mon_shambler.qc:325
void ad_sham_casting (glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_litframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_casting, 3);
	const Ent self = game::self ();
	float ad_litpoint, t0;
	int t1;
	glm::vec3 ad_dir, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_attachment) ad_sham_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_sham_create_attachment();
	}
	// if (ad_litframe == 0) ad_sham_setup_attachment();
	if (ad_litframe == 0.0f)
	{
		qc::ad_sham_setup_attachment();
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
	// self.ad_attachment.angles = self.angles;
	Ent (self->ad_attachment).set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = ad_litframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_litframe);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.pos1 = self.origin + ad_attack_vector(ad_leftofs);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector(ad_leftofs);
	self.set (&qfields::pos1, v0);
	// self.pos2 = self.origin + ad_attack_vector(ad_rightofs);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector(ad_rightofs);
	self.set (&qfields::pos2, v0);
	// ad_dir = normalize(self.pos2 - self.pos1);
	ad_dir = qbi::normalize(self->pos2 - self->pos1);
	// ad_litpoint = vlen(self.pos2 - self.pos1) * random();
	t0 = qbi::vlen(self->pos2 - self->pos1);
	ad_litpoint = t0 * qbi::random();
	// self.ad_pos3 = self.pos1 + (ad_dir*ad_litpoint);
	self.set (&qfields::ad_pos3, self->pos1 + (ad_dir * ad_litpoint));
	// ad_particle_explode(self.ad_pos3, 5+random()*5, 0.2+random(), ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_SKULLUP);
	t0 = qbi::random() * 5.0f;
	t0 = 5.0f + t0;
	t1 = QI(0.200000003f + qbi::random());
	qc::ad_particle_explode(self->ad_pos3, t0, QF(t1), G->FL_CLIENT_, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// };
}

// ad/ad_mon_shambler.qc:359
void ad_sham_magic1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic1, 2);
	// void() ad_sham_magic1 =[ $magic1, ad_sham_magic2 ] {ad_ai_face();ad_sham_reset_attachment();
	QCPP_STATE(65.0f, G->ad_sham_magic2);
	QCPP_CALL(546081, 0, qct::ad_ai_face);
	QCPP_CALL(546082, 0, qct::ad_sham_reset_attachment);
	// sound (self, ad_CHAN_WEAPON, "shambler/sattck1.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55596, "shambler/sattck1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(546088, 5, qct::sound);
}

// ad/ad_mon_shambler.qc:361
void ad_sham_magic2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic2, 5);
	// void() ad_sham_magic2 =[ $magic2, ad_sham_magic3 ] {
	QCPP_STATE(66.0f, G->ad_sham_magic3);
	// ad_sham_casting('0 43 61','16 -4 75',0);};
	QSETV(OFS_PARM0, glm::vec3(0.0f, 43.0f, 61.0f));
	QSETV(OFS_PARM1, glm::vec3(16.0f, -4.0f, 75.0f));
	F(OFS_PARM2) = 0.0f;
	QCPP_CALL(546094, 3, qct::ad_sham_casting);
}

// ad/ad_mon_shambler.qc:363
void ad_sham_magic3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic3, 2);
	// void() ad_sham_magic3 =[ $magic3, ad_sham_magic3b ] {ad_ai_face();
	QCPP_STATE(67.0f, G->ad_sham_magic3b);
	QCPP_CALL(546097, 0, qct::ad_ai_face);
	// ad_sham_casting('-16 42 69','7 0 80',1);};
	QSETV(OFS_PARM0, glm::vec3(-16.0f, 42.0f, 69.0f));
	QSETV(OFS_PARM1, glm::vec3(7.0f, 0.0f, 80.0f));
	F(OFS_PARM2) = 1.0f;
	QCPP_CALL(546101, 3, qct::ad_sham_casting);
}

// ad/ad_mon_shambler.qc:365
void ad_sham_magic3b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic3b, 2);
	// void() ad_sham_magic3b =[ $magic3, ad_sham_magic4 ] {ad_ai_face();
	QCPP_STATE(67.0f, G->ad_sham_magic4);
	QCPP_CALL(546104, 0, qct::ad_ai_face);
	// ad_sham_casting('-14 38 68','8 6 78',2);};
	QSETV(OFS_PARM0, glm::vec3(-14.0f, 38.0f, 68.0f));
	QSETV(OFS_PARM1, glm::vec3(8.0f, 6.0f, 78.0f));
	F(OFS_PARM2) = 2.0f;
	QCPP_CALL(546108, 3, qct::ad_sham_casting);
}

// ad/ad_mon_shambler.qc:367
void ad_sham_magic4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic4, 3);
	// void() ad_sham_magic4 =[ $magic4, ad_sham_magic5 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(68.0f, G->ad_sham_magic5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546112, 1, qct::ad_monster_footstep);
	// ad_sham_casting('-22 35 75','6 3 80',3);};
	QSETV(OFS_PARM0, glm::vec3(-22.0f, 35.0f, 75.0f));
	QSETV(OFS_PARM1, glm::vec3(6.0f, 3.0f, 80.0f));
	F(OFS_PARM2) = 3.0f;
	QCPP_CALL(546116, 3, qct::ad_sham_casting);
}

// ad/ad_mon_shambler.qc:369
void ad_sham_magic5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic5, 5);
	// void() ad_sham_magic5 =[ $magic5, ad_sham_magic6 ] {
	QCPP_STATE(69.0f, G->ad_sham_magic6);
	// ad_sham_casting('-3 26 88','19 -9 81',4);};
	QSETV(OFS_PARM0, glm::vec3(-3.0f, 26.0f, 88.0f));
	QSETV(OFS_PARM1, glm::vec3(19.0f, -9.0f, 81.0f));
	F(OFS_PARM2) = 4.0f;
	QCPP_CALL(546122, 3, qct::ad_sham_casting);
}

// ad/ad_mon_shambler.qc:371
void ad_sham_magic6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic6, 2);
	// void() ad_sham_magic6 =[ $magic6, ad_sham_magic9 ] {ad_sham_lightning();
	QCPP_STATE(70.0f, G->ad_sham_magic9);
	QCPP_CALL(546125, 0, qct::ad_sham_lightning);
	// sound (self, ad_CHAN_WEAPON, "shambler/sboom.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55597, "shambler/sboom.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(546131, 5, qct::sound);
}

// ad/ad_mon_shambler.qc:373
void ad_sham_magic9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic9, 2);
	// void() ad_sham_magic9 =[ $magic9, ad_sham_magic10 ] {ad_sham_lightning();};
	QCPP_STATE(73.0f, G->ad_sham_magic10);
	QCPP_CALL(546134, 0, qct::ad_sham_lightning);
}

// ad/ad_mon_shambler.qc:374
void ad_sham_magic10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic10, 2);
	// void() ad_sham_magic10=[ $magic10,ad_sham_magic11 ] {ad_sham_lightning();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(74.0f, G->ad_sham_magic11);
	QCPP_CALL(546137, 0, qct::ad_sham_lightning);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546139, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_shambler.qc:375
void ad_sham_magic11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic11, 3);
	// void() ad_sham_magic11=[ $magic11,ad_sham_magic12 ] {
	QCPP_STATE(75.0f, G->ad_sham_magic12);
	// if (ad_skill == ad_SKILL_NIGHTMARE) ad_sham_lightning();};
	if (G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_sham_lightning();
	}
}

// ad/ad_mon_shambler.qc:377
void ad_sham_magic12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_magic12, 2);
	// void() ad_sham_magic12 =[ $magic12, ad_sham_run1] {};
	QCPP_STATE(76.0f, G->ad_sham_run1);
}

// ad/ad_mon_shambler.qc:380
void ad_sham_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_pain1, 2);
	// void() ad_sham_pain1 =[$pain1, ad_sham_pain2] {};
	QCPP_STATE(77.0f, G->ad_sham_pain2);
}

// ad/ad_mon_shambler.qc:381
void ad_sham_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_pain2, 2);
	// void() ad_sham_pain2 =[$pain2, ad_sham_pain3] {};
	QCPP_STATE(78.0f, G->ad_sham_pain3);
}

// ad/ad_mon_shambler.qc:382
void ad_sham_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_pain3, 2);
	// void() ad_sham_pain3 =[$pain3, ad_sham_pain4] {};
	QCPP_STATE(79.0f, G->ad_sham_pain4);
}

// ad/ad_mon_shambler.qc:383
void ad_sham_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_pain4, 2);
	// void() ad_sham_pain4 =[$pain4, ad_sham_pain5] {};
	QCPP_STATE(80.0f, G->ad_sham_pain5);
}

// ad/ad_mon_shambler.qc:384
void ad_sham_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_pain5, 2);
	// void() ad_sham_pain5 =[$pain5, ad_sham_pain6] {};
	QCPP_STATE(81.0f, G->ad_sham_pain6);
}

// ad/ad_mon_shambler.qc:385
void ad_sham_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_pain6, 2);
	// void() ad_sham_pain6 =[$pain6, ad_sham_run1] {};
	QCPP_STATE(82.0f, G->ad_sham_run1);
}

// ad/ad_mon_shambler.qc:389
void ad_sham_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_pain, 1);
	const Ent self = game::self ();
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_sham_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_sham_pain1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.6;
			self.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_sham_pain1 ();
			qc::ad_sham_pain1();
		}
		// };
	}
}

// ad/ad_mon_shambler.qc:410
void ad_sham_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death1, 2);
	// void() ad_sham_death1  =[ $death1,  ad_sham_death2  ] {};
	QCPP_STATE(83.0f, G->ad_sham_death2);
}

// ad/ad_mon_shambler.qc:411
void ad_sham_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death2, 2);
	// void() ad_sham_death2  =[ $death2,  ad_sham_death3  ] {ad_monster_check_gib();};
	QCPP_STATE(84.0f, G->ad_sham_death3);
	QCPP_CALL(546191, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_shambler.qc:412
void ad_sham_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death3, 2);
	// void() ad_sham_death3  =[ $death3,  ad_sham_death4  ] {ad_monster_check_gib();
	QCPP_STATE(85.0f, G->ad_sham_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_shambler.qc:414
void ad_sham_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death4, 2);
	// void() ad_sham_death4  =[ $death4,  ad_sham_death5  ] {};
	QCPP_STATE(86.0f, G->ad_sham_death5);
}

// ad/ad_mon_shambler.qc:415
void ad_sham_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death5, 2);
	// void() ad_sham_death5  =[ $death5,  ad_sham_death6  ] {};
	QCPP_STATE(87.0f, G->ad_sham_death6);
}

// ad/ad_mon_shambler.qc:416
void ad_sham_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death6, 2);
	// void() ad_sham_death6  =[ $death6,  ad_sham_death7  ] {};
	QCPP_STATE(88.0f, G->ad_sham_death7);
}

// ad/ad_mon_shambler.qc:417
void ad_sham_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death7, 2);
	// void() ad_sham_death7  =[ $death7,  ad_sham_death8  ] {};
	QCPP_STATE(89.0f, G->ad_sham_death8);
}

// ad/ad_mon_shambler.qc:418
void ad_sham_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death8, 2);
	// void() ad_sham_death8  =[ $death8,  ad_sham_death9  ] {};
	QCPP_STATE(90.0f, G->ad_sham_death9);
}

// ad/ad_mon_shambler.qc:419
void ad_sham_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death9, 2);
	// void() ad_sham_death9  =[ $death9,  ad_sham_death10 ] {};
	QCPP_STATE(91.0f, G->ad_sham_death10);
}

// ad/ad_mon_shambler.qc:420
void ad_sham_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death10, 2);
	// void() ad_sham_death10 =[ $death10, ad_sham_death11 ] {ad_monster_death_postcheck();};
	QCPP_STATE(92.0f, G->ad_sham_death11);
	QCPP_CALL(546211, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_shambler.qc:421
void ad_sham_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_death11, 2);
	// void() ad_sham_death11 =[ $death11, ad_sham_death11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(93.0f, G->ad_sham_death11);
	QCPP_CALL(546214, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_shambler.qc:425
void ad_sham_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_die, 1);
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment();
	// ad_sham_remove_attachment();
	qc::ad_sham_remove_attachment();
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "shambler/sdeath.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55598, "shambler/sdeath.wav"), 1.0f, G->TRUE_);
		// ad_sham_death1 ();
		qc::ad_sham_death1();
	}
	// };
}

// ad/ad_mon_shambler.qc:461
void ad_sham_wakeup1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_wakeup1, 7);
	// void() ad_sham_wakeup1 =[ $smash7,  ad_sham_wakeup2 ] {
	QCPP_STATE(41.0f, G->ad_sham_wakeup2);
	// sound (self, ad_CHAN_VOICE, "shambler/melee1.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55601, "shambler/melee1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(546235, 5, qct::sound);
}

// ad/ad_mon_shambler.qc:463
void ad_sham_wakeup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_wakeup2, 2);
	// void() ad_sham_wakeup2 =[ $smash9,  ad_sham_wakeup3 ] {};
	QCPP_STATE(43.0f, G->ad_sham_wakeup3);
}

// ad/ad_mon_shambler.qc:464
void ad_sham_wakeup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_wakeup3, 2);
	// void() ad_sham_wakeup3 =[ $smash10, ad_sham_wakeup4 ] {};
	QCPP_STATE(44.0f, G->ad_sham_wakeup4);
}

// ad/ad_mon_shambler.qc:465
void ad_sham_wakeup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_wakeup4, 2);
	// void() ad_sham_wakeup4 =[ $smash11, ad_sham_wakeup5 ] {};
	QCPP_STATE(45.0f, G->ad_sham_wakeup5);
}

// ad/ad_mon_shambler.qc:466
void ad_sham_wakeup5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_wakeup5, 2);
	// void() ad_sham_wakeup5 =[ $smash12, ad_sham_run1 ] {};
	QCPP_STATE(46.0f, G->ad_sham_run1);
}

// ad/ad_mon_shambler.qc:472
void ad_monster_shambler ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_shambler, 1);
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
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// self.mdl = "progs/mon_shambler.mdl";
		game::self ().set (&qfields::mdl, game::Str (QSTR(68832, "progs/mon_shambler.mdl")));
		// self.ad_headmdl = "progs/h_shambler.mdl";  // Large head
		game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(68833, "progs/h_shambler.mdl")));
		// self.ad_gib1mdl = "progs/gib_blclaw1.mdl";  // Left claw
		game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(68834, "progs/gib_blclaw1.mdl")));
		// self.ad_gib2mdl = "progs/gib_blclaw2.mdl";  // Right claw
		game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(68835, "progs/gib_blclaw2.mdl")));
		// self.ad_gib3mdl = "progs/gib_blfoot1.mdl";  // foot
		game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(68836, "progs/gib_blfoot1.mdl")));
		// self.ad_gib4mdl = "progs/gib_blfoot2.mdl";  // foot
		game::self ().set (&qfields::ad_gib4mdl, game::Str (QSTR(68837, "progs/gib_blfoot2.mdl")));
		// else {
		// self.mdl = "progs/mon_shambler.mdl";
	}
	else
	{
		game::self ().set (&qfields::mdl, game::Str (QSTR(68832, "progs/mon_shambler.mdl")));
		// self.ad_headmdl = "progs/h_shambler.mdl";  // Large head
		game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(68833, "progs/h_shambler.mdl")));
		// self.ad_gib1mdl = "progs/gib_shclaw1.mdl";  // Left claw
		game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(68838, "progs/gib_shclaw1.mdl")));
		// self.ad_gib2mdl = "progs/gib_shclaw2.mdl";  // Right claw
		game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(68839, "progs/gib_shclaw2.mdl")));
		// self.ad_gib3mdl = "progs/gib_shfoot1.mdl";  // foot
		game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(68840, "progs/gib_shfoot1.mdl")));
		// self.ad_gib4mdl = "progs/gib_shfoot2.mdl";  // foot
		game::self ().set (&qfields::ad_gib4mdl, game::Str (QSTR(68841, "progs/gib_shfoot2.mdl")));
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_SHAMLIT);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHAMLIT);
	// precache_model ("progs/s_light.mdl");
	QBUILTIN(qb::precache_model, QSTR(55594, "progs/s_light.mdl"));
	// precache_model ("progs/bolt.mdl");
	QBUILTIN(qb::precache_model, QSTR(55595, "progs/bolt.mdl"));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib3mdl.bits ());
	// precache_model (self.ad_gib4mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib4mdl.bits ());
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	game::self ().set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip < 0.25) self.ad_gib1mdl = self.ad_gib4mdl;
	if (E(G->self)->lip < 0.25f)
	{
		game::self ().set (&qfields::ad_gib1mdl, E(G->self)->ad_gib4mdl);
		// else if (self.lip < 0.5) self.ad_gib2mdl = self.ad_gib4mdl;
	}
	else if (E(G->self)->lip < 0.5f)
	{
		game::self ().set (&qfields::ad_gib2mdl, E(G->self)->ad_gib4mdl);
		// else if (self.lip < 0.75) self.ad_gib3mdl = self.ad_gib4mdl;
	}
	else if (E(G->self)->lip < 0.75f)
	{
		game::self ().set (&qfields::ad_gib3mdl, E(G->self)->ad_gib4mdl);
	}
	// self.ad_idle_sound = "shambler/sidle.wav";
	game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(55600, "shambler/sidle.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
	// precache_sound ("shambler/sdeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55598, "shambler/sdeath.wav"));
	// self.ad_pain_sound = "shambler/shurt2.wav";
	game::self ().set (&qfields::ad_pain_sound, game::Str (QSTR(55599, "shambler/shurt2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_pain_sound.bits ());
	// precache_sound ("shambler/sattck1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55596, "shambler/sattck1.wav"));
	// precache_sound ("shambler/sboom.wav");
	QBUILTIN(qb::precache_sound, QSTR(55597, "shambler/sboom.wav"));
	// precache_sound ("shambler/melee1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55601, "shambler/melee1.wav"));
	// precache_sound ("shambler/melee2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55602, "shambler/melee2.wav"));
	// self.ad_meleehitsound = "shambler/smack.wav";
	game::self ().set (&qfields::ad_meleehitsound, game::Str (QSTR(55603, "shambler/smack.wav")));
	// precache_sound (self.ad_meleehitsound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_meleehitsound.bits ());
	// self.ad_sight_sound = "shambler/ssight.wav";
	game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(53631, "shambler/ssight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound.bits ());
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.ad_exactskin = 1;    // New green skin
		game::self ().set (&qfields::ad_exactskin, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_MASSIVE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->MOVETYPE_BOUNCE_);
	}
	// if (self.health < 1) self.health = ad_HP_MONSHAMBLER;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_TRAILER_CLEAN_RADIUS_);
	}
	// self.ad_gibhealth = -60;
	game::self ().set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // In one peice
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;    // Really low chance of pain
	game::self ().set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // Long pause on pain
	game::self ().set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_steptype = ad_FS_TYPELARGE;  // Large stomping feet
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_blockudeath = ad_TRUE;   // No player gib sound
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_attack_offset = '0 0 40';  // Between hands
	game::self ().set (&qfields::ad_attack_offset, glm::vec3(0.0f, 0.0f, 40.0f));
	// self.ad_deathstring = " was smashed by a Shambler\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(56601, " was smashed by a Shambler\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = 0.5; self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_rockets, 0.5f);
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	// self.ad_th_checkattack = ad_ShamCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_ShamCheckAttack);
	// self.ad_th_stand = ad_sham_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_sham_stand1);
	// self.ad_th_walk = ad_sham_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_sham_walk1);
	// self.ad_th_run = ad_sham_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_sham_run1);
	// self.ad_th_die = ad_sham_die;
	game::self ().set (&qfields::ad_th_die, G->ad_sham_die);
	// self.ad_th_melee = ad_sham_melee;
	game::self ().set (&qfields::ad_th_melee, G->ad_sham_melee);
	// self.ad_th_missile = ad_sham_magic1;
	game::self ().set (&qfields::ad_th_missile, G->ad_sham_magic1);
	// self.ad_th_pain = ad_sham_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_sham_pain);
	// self.ad_th_wakeup = ad_sham_wakeup1;
	game::self ().set (&qfields::ad_th_wakeup, G->ad_sham_wakeup1);
	// self.ad_classtype = ad_CT_MONSHAM;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONSHAM);
	// self.ad_classgroup = ad_CG_SHAM;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_SHAM);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_sham_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand1 ();
	QCPP_DONEG();
}
void ad_sham_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand2 ();
	QCPP_DONEG();
}
void ad_sham_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand3 ();
	QCPP_DONEG();
}
void ad_sham_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand4 ();
	QCPP_DONEG();
}
void ad_sham_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand5 ();
	QCPP_DONEG();
}
void ad_sham_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand6 ();
	QCPP_DONEG();
}
void ad_sham_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand7 ();
	QCPP_DONEG();
}
void ad_sham_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand8 ();
	QCPP_DONEG();
}
void ad_sham_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand9 ();
	QCPP_DONEG();
}
void ad_sham_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand10 ();
	QCPP_DONEG();
}
void ad_sham_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand11 ();
	QCPP_DONEG();
}
void ad_sham_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand12 ();
	QCPP_DONEG();
}
void ad_sham_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand13 ();
	QCPP_DONEG();
}
void ad_sham_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand14 ();
	QCPP_DONEG();
}
void ad_sham_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand15 ();
	QCPP_DONEG();
}
void ad_sham_stand16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand16 ();
	QCPP_DONEG();
}
void ad_sham_stand17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand17 ();
	QCPP_DONEG();
}
void ad_sham_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk1 ();
	QCPP_DONEG();
}
void ad_sham_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk2 ();
	QCPP_DONEG();
}
void ad_sham_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk3 ();
	QCPP_DONEG();
}
void ad_sham_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk4 ();
	QCPP_DONEG();
}
void ad_sham_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk5 ();
	QCPP_DONEG();
}
void ad_sham_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk6 ();
	QCPP_DONEG();
}
void ad_sham_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk7 ();
	QCPP_DONEG();
}
void ad_sham_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk8 ();
	QCPP_DONEG();
}
void ad_sham_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk9 ();
	QCPP_DONEG();
}
void ad_sham_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk10 ();
	QCPP_DONEG();
}
void ad_sham_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk11 ();
	QCPP_DONEG();
}
void ad_sham_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk12 ();
	QCPP_DONEG();
}
void ad_sham_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run1 ();
	QCPP_DONEG();
}
void ad_sham_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run2 ();
	QCPP_DONEG();
}
void ad_sham_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run3 ();
	QCPP_DONEG();
}
void ad_sham_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run4 ();
	QCPP_DONEG();
}
void ad_sham_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run5 ();
	QCPP_DONEG();
}
void ad_sham_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run6 ();
	QCPP_DONEG();
}
void ad_sham_meleeattack ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_meleeattack (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_sham_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash1 ();
	QCPP_DONEG();
}
void ad_sham_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash2 ();
	QCPP_DONEG();
}
void ad_sham_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash3 ();
	QCPP_DONEG();
}
void ad_sham_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash4 ();
	QCPP_DONEG();
}
void ad_sham_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash5 ();
	QCPP_DONEG();
}
void ad_sham_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash6 ();
	QCPP_DONEG();
}
void ad_sham_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash7 ();
	QCPP_DONEG();
}
void ad_sham_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash8 ();
	QCPP_DONEG();
}
void ad_sham_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash9 ();
	QCPP_DONEG();
}
void ad_sham_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash10 ();
	QCPP_DONEG();
}
void ad_sham_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash11 ();
	QCPP_DONEG();
}
void ad_sham_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash12 ();
	QCPP_DONEG();
}
void ad_sham_swingl1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl1 ();
	QCPP_DONEG();
}
void ad_sham_swingl2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl2 ();
	QCPP_DONEG();
}
void ad_sham_swingl3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl3 ();
	QCPP_DONEG();
}
void ad_sham_swingl4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl4 ();
	QCPP_DONEG();
}
void ad_sham_swingl5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl5 ();
	QCPP_DONEG();
}
void ad_sham_swingl6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl6 ();
	QCPP_DONEG();
}
void ad_sham_swingl7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl7 ();
	QCPP_DONEG();
}
void ad_sham_swingl8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl8 ();
	QCPP_DONEG();
}
void ad_sham_swingl9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl9 ();
	QCPP_DONEG();
}
void ad_sham_swingr1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr1 ();
	QCPP_DONEG();
}
void ad_sham_swingr2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr2 ();
	QCPP_DONEG();
}
void ad_sham_swingr3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr3 ();
	QCPP_DONEG();
}
void ad_sham_swingr4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr4 ();
	QCPP_DONEG();
}
void ad_sham_swingr5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr5 ();
	QCPP_DONEG();
}
void ad_sham_swingr6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr6 ();
	QCPP_DONEG();
}
void ad_sham_swingr7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr7 ();
	QCPP_DONEG();
}
void ad_sham_swingr8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr8 ();
	QCPP_DONEG();
}
void ad_sham_swingr9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr9 ();
	QCPP_DONEG();
}
void ad_sham_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_melee ();
	QCPP_DONEG();
}
void ad_sham_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_create_attachment ();
	QCPP_DONEG();
}
void ad_sham_reset_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_reset_attachment ();
	QCPP_DONEG();
}
void ad_sham_setup_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_setup_attachment ();
	QCPP_DONEG();
}
void ad_sham_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_remove_attachment ();
	QCPP_DONEG();
}
void ad_sham_lightning ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_lightning ();
	QCPP_DONEG();
}
void ad_sham_casting ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_casting (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_sham_magic1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic1 ();
	QCPP_DONEG();
}
void ad_sham_magic2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic2 ();
	QCPP_DONEG();
}
void ad_sham_magic3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic3 ();
	QCPP_DONEG();
}
void ad_sham_magic3b ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic3b ();
	QCPP_DONEG();
}
void ad_sham_magic4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic4 ();
	QCPP_DONEG();
}
void ad_sham_magic5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic5 ();
	QCPP_DONEG();
}
void ad_sham_magic6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic6 ();
	QCPP_DONEG();
}
void ad_sham_magic9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic9 ();
	QCPP_DONEG();
}
void ad_sham_magic10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic10 ();
	QCPP_DONEG();
}
void ad_sham_magic11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic11 ();
	QCPP_DONEG();
}
void ad_sham_magic12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic12 ();
	QCPP_DONEG();
}
void ad_sham_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain1 ();
	QCPP_DONEG();
}
void ad_sham_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain2 ();
	QCPP_DONEG();
}
void ad_sham_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain3 ();
	QCPP_DONEG();
}
void ad_sham_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain4 ();
	QCPP_DONEG();
}
void ad_sham_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain5 ();
	QCPP_DONEG();
}
void ad_sham_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain6 ();
	QCPP_DONEG();
}
void ad_sham_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_sham_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death1 ();
	QCPP_DONEG();
}
void ad_sham_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death2 ();
	QCPP_DONEG();
}
void ad_sham_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death3 ();
	QCPP_DONEG();
}
void ad_sham_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death4 ();
	QCPP_DONEG();
}
void ad_sham_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death5 ();
	QCPP_DONEG();
}
void ad_sham_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death6 ();
	QCPP_DONEG();
}
void ad_sham_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death7 ();
	QCPP_DONEG();
}
void ad_sham_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death8 ();
	QCPP_DONEG();
}
void ad_sham_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death9 ();
	QCPP_DONEG();
}
void ad_sham_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death10 ();
	QCPP_DONEG();
}
void ad_sham_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death11 ();
	QCPP_DONEG();
}
void ad_sham_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_die ();
	QCPP_DONEG();
}
void ad_sham_wakeup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup1 ();
	QCPP_DONEG();
}
void ad_sham_wakeup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup2 ();
	QCPP_DONEG();
}
void ad_sham_wakeup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup3 ();
	QCPP_DONEG();
}
void ad_sham_wakeup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup4 ();
	QCPP_DONEG();
}
void ad_sham_wakeup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup5 ();
	QCPP_DONEG();
}
void ad_monster_shambler ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_shambler ();
	QCPP_DONEG();
}
} // namespace qct
