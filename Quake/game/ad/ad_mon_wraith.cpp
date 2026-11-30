// ad_mon_wraith.cpp -- the game code of QuakeC's ad/ad_mon_wraith.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_wraith.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_wraith.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int pointcontents = 36;
constexpr int traceline = 15;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int particleeffectnum = 9676;
constexpr int pointparticles = 9677;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_wraith_stand1 = 17686;
constexpr int ad_wraith_stand2 = 17687;
constexpr int ad_wraith_stand3 = 17688;
constexpr int ad_wraith_stand4 = 17689;
constexpr int ad_wraith_stand5 = 17690;
constexpr int ad_wraith_stand6 = 17691;
constexpr int ad_wraith_stand7 = 17692;
constexpr int ad_wraith_stand8 = 17693;
constexpr int ad_wraith_stand9 = 17694;
constexpr int ad_wraith_stand10 = 17695;
constexpr int ad_wraith_stand11 = 17696;
constexpr int ad_wraith_stand12 = 17697;
constexpr int ad_wraith_walk1 = 17698;
constexpr int ad_wraith_walk2 = 17699;
constexpr int ad_wraith_walk3 = 17700;
constexpr int ad_wraith_walk4 = 17701;
constexpr int ad_wraith_walk5 = 17702;
constexpr int ad_wraith_walk6 = 17703;
constexpr int ad_wraith_walk7 = 17704;
constexpr int ad_wraith_walk8 = 17705;
constexpr int ad_wraith_walk9 = 17706;
constexpr int ad_wraith_walk10 = 17707;
constexpr int ad_wraith_run1 = 17708;
constexpr int ad_wraith_run2 = 17709;
constexpr int ad_wraith_run3 = 17710;
constexpr int ad_wraith_run4 = 17711;
constexpr int ad_wraith_run5 = 17712;
constexpr int ad_wraith_run6 = 17713;
constexpr int ad_wraith_run7 = 17714;
constexpr int ad_wraith_run8 = 17715;
constexpr int ad_wraith_run9 = 17716;
constexpr int ad_wraith_run10 = 17717;
constexpr int ad_wraith_create_attachment = 17718;
constexpr int ad_wraith_finish_attachment = 17719;
constexpr int ad_wraith_remove_attachment = 17720;
constexpr int ad_debuff_fade = 17721;
constexpr int ad_wraith_debuff_chunk = 17722;
constexpr int ad_wraith_debuff_shrink = 17723;
constexpr int ad_wraith_fire_touch = 17724;
constexpr int ad_wraith_fire_think = 17725;
constexpr int ad_wraith_debuff_explode = 17726;
constexpr int ad_wraith_debuff_trail = 17727;
constexpr int ad_wraith_debuffball = 17728;
constexpr int ad_wraith_debuff = 17729;
constexpr int ad_wraith_debuff1 = 17730;
constexpr int ad_wraith_magicA2 = 17731;
constexpr int ad_wraith_magicA3 = 17732;
constexpr int ad_wraith_magicA4 = 17733;
constexpr int ad_wraith_magicA5 = 17734;
constexpr int ad_wraith_magicA6 = 17735;
constexpr int ad_wraith_magicA7 = 17736;
constexpr int ad_wraith_magicA8 = 17737;
constexpr int ad_wraith_magicA9 = 17738;
constexpr int ad_wraith_magicA10 = 17739;
constexpr int ad_wraith_magicA11 = 17740;
constexpr int ad_wraith_magicA12 = 17741;
constexpr int ad_wraith_magicA13 = 17742;
constexpr int ad_wraith_magicA14 = 17743;
constexpr int ad_wraith_nailball = 17744;
constexpr int ad_wraith_firenails = 17745;
constexpr int ad_wraith_nails1 = 17746;
constexpr int ad_wraith_magicC2 = 17747;
constexpr int ad_wraith_magicC3 = 17748;
constexpr int ad_wraith_magicC4 = 17749;
constexpr int ad_wraith_magicC5 = 17750;
constexpr int ad_wraith_magicC6 = 17751;
constexpr int ad_wraith_magicC7 = 17752;
constexpr int ad_wraith_magicC8 = 17753;
constexpr int ad_wraith_magicC9 = 17754;
constexpr int ad_wraith_magicC10 = 17755;
constexpr int ad_wraith_magicC11 = 17756;
constexpr int ad_wraith_magicC12 = 17757;
constexpr int ad_wraith_magicC13 = 17758;
constexpr int ad_wraith_magicC14 = 17759;
constexpr int ad_wraith_magicC15 = 17760;
constexpr int ad_Setup_WraithEgg = 17761;
constexpr int ad_wraith_minion1 = 17762;
constexpr int ad_wraith_magicB2 = 17763;
constexpr int ad_wraith_magicB3 = 17764;
constexpr int ad_wraith_magicB4 = 17765;
constexpr int ad_wraith_magicB5 = 17766;
constexpr int ad_wraith_magicB6 = 17767;
constexpr int ad_wraith_magicB7 = 17768;
constexpr int ad_wraith_magicB8 = 17769;
constexpr int ad_wraith_magicB9 = 17770;
constexpr int ad_wraith_magicB10 = 17771;
constexpr int ad_wraith_magicB11 = 17772;
constexpr int ad_wraith_magicB12 = 17773;
constexpr int ad_wraith_magicB13 = 17774;
constexpr int ad_wraith_magic = 17775;
constexpr int ad_wraith_painA1 = 17776;
constexpr int ad_wraith_painA2 = 17777;
constexpr int ad_wraith_painA3 = 17778;
constexpr int ad_wraith_painA4 = 17779;
constexpr int ad_wraith_painA5 = 17780;
constexpr int ad_wraith_painA6 = 17781;
constexpr int ad_wraith_painB1 = 17782;
constexpr int ad_wraith_painB2 = 17783;
constexpr int ad_wraith_painB3 = 17784;
constexpr int ad_wraith_painB4 = 17785;
constexpr int ad_wraith_painB5 = 17786;
constexpr int ad_wraith_painB6 = 17787;
constexpr int ad_wraith_painB7 = 17788;
constexpr int ad_wraith_painB8 = 17789;
constexpr int ad_wraith_painB9 = 17790;
constexpr int ad_wraith_painB10 = 17791;
constexpr int ad_wraith_painB11 = 17792;
constexpr int ad_wraith_pain = 17793;
constexpr int ad_wraith_death2 = 17794;
constexpr int ad_wraith_death3 = 17795;
constexpr int ad_wraith_death4 = 17796;
constexpr int ad_wraith_death5 = 17797;
constexpr int ad_wraith_death7 = 17798;
constexpr int ad_wraith_death9 = 17799;
constexpr int ad_wraith_death11 = 17800;
constexpr int ad_wraith_death13 = 17801;
constexpr int ad_wraith_death15 = 17802;
constexpr int ad_wraith_die = 17803;
constexpr int ad_monster_wraith = 17804;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_wraith.qc:54
void ad_wraith_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand1, 2);
	// void() ad_wraith_stand1 =[ $stand4, ad_wraith_stand2 ] { ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_wraith_stand2);
	QCPP_CALL(588014, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(588015, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:55
void ad_wraith_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand2, 2);
	// void() ad_wraith_stand2 =[ $stand5, ad_wraith_stand3 ] { ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_wraith_stand3);
	QCPP_CALL(588018, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:56
void ad_wraith_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand3, 2);
	// void() ad_wraith_stand3 =[ $stand6, ad_wraith_stand4 ] { ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_wraith_stand4);
	QCPP_CALL(588021, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:57
void ad_wraith_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand4, 2);
	// void() ad_wraith_stand4 =[ $stand7, ad_wraith_stand5 ] { ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_wraith_stand5);
	QCPP_CALL(588024, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:58
void ad_wraith_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand5, 2);
	// void() ad_wraith_stand5 =[ $stand8, ad_wraith_stand6 ] { ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_wraith_stand6);
	QCPP_CALL(588027, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:59
void ad_wraith_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand6, 2);
	// void() ad_wraith_stand6 =[ $stand9, ad_wraith_stand7 ] { ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_wraith_stand7);
	QCPP_CALL(588030, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:60
void ad_wraith_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand7, 2);
	// void() ad_wraith_stand7 =[ $stand9, ad_wraith_stand8 ] { ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_wraith_stand8);
	QCPP_CALL(588033, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:61
void ad_wraith_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand8, 2);
	// void() ad_wraith_stand8 =[ $stand8, ad_wraith_stand9 ] { ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_wraith_stand9);
	QCPP_CALL(588036, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:62
void ad_wraith_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand9, 2);
	// void() ad_wraith_stand9 =[ $stand7, ad_wraith_stand10 ] { ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_wraith_stand10);
	QCPP_CALL(588039, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:63
void ad_wraith_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand10, 2);
	// void() ad_wraith_stand10 =[ $stand6, ad_wraith_stand11 ] { ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_wraith_stand11);
	QCPP_CALL(588042, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:64
void ad_wraith_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand11, 2);
	// void() ad_wraith_stand11 =[ $stand5, ad_wraith_stand12 ] { ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_wraith_stand12);
	QCPP_CALL(588045, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:65
void ad_wraith_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand12, 2);
	// void() ad_wraith_stand12 =[ $stand4, ad_wraith_stand1 ] { ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_wraith_stand1);
	QCPP_CALL(588048, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wraith.qc:68
void ad_wraith_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk1, 2);
	// void() ad_wraith_walk1 =[ $stand3, ad_wraith_walk2 ] { ad_monster_idle_sound();ad_ai_walk(8);};
	QCPP_STATE(3.0f, G->ad_wraith_walk2);
	QCPP_CALL(588051, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(588053, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:69
void ad_wraith_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk2, 3);
	// void() ad_wraith_walk2 =[ $stand4, ad_wraith_walk3 ] { ad_ai_walk(7);};
	QCPP_STATE(4.0f, G->ad_wraith_walk3);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(588057, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:70
void ad_wraith_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk3, 3);
	// void() ad_wraith_walk3 =[ $stand5, ad_wraith_walk4 ] { ad_ai_walk(7);};
	QCPP_STATE(5.0f, G->ad_wraith_walk4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(588061, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:71
void ad_wraith_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk4, 3);
	// void() ad_wraith_walk4 =[ $stand6, ad_wraith_walk5 ] { ad_ai_walk(6);};
	QCPP_STATE(6.0f, G->ad_wraith_walk5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(588065, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:72
void ad_wraith_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk5, 3);
	// void() ad_wraith_walk5 =[ $stand7, ad_wraith_walk6 ] { ad_ai_walk(6);};
	QCPP_STATE(7.0f, G->ad_wraith_walk6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(588069, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:73
void ad_wraith_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk6, 3);
	// void() ad_wraith_walk6 =[ $stand8, ad_wraith_walk7 ] { ad_ai_walk(5);};
	QCPP_STATE(8.0f, G->ad_wraith_walk7);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(588073, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:74
void ad_wraith_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk7, 3);
	// void() ad_wraith_walk7 =[ $stand9, ad_wraith_walk8 ] { ad_ai_walk(5);};
	QCPP_STATE(9.0f, G->ad_wraith_walk8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(588077, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:75
void ad_wraith_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk8, 3);
	// void() ad_wraith_walk8 =[ $stand10, ad_wraith_walk9 ] { ad_ai_walk(4);};
	QCPP_STATE(10.0f, G->ad_wraith_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(588081, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:76
void ad_wraith_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk9, 3);
	// void() ad_wraith_walk9 =[ $stand11, ad_wraith_walk10 ] { ad_ai_walk(8);};
	QCPP_STATE(11.0f, G->ad_wraith_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(588085, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:77
void ad_wraith_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk10, 3);
	// void() ad_wraith_walk10 =[ $stand12, ad_wraith_walk1 ] { ad_ai_walk(8);};
	QCPP_STATE(12.0f, G->ad_wraith_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(588089, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wraith.qc:80
void ad_wraith_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run1, 2);
	float t0, t1, t2;
	// void() ad_wraith_run1 =[ $stand3, ad_wraith_run2 ] {ad_monster_idle_sound();
	QCPP_STATE(3.0f, G->ad_wraith_run2);
	qc::ad_monster_idle_sound();
	// if (self.ad_meleeattack < time) {
	if (E(G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() + random() + random() * 4);
		t0 = G->time + 4.0f;
		t1 = qbi::random();
		t1 = t1 + qbi::random();
		t2 = qbi::random() * 4.0f;
		t0 = t0 + (t1 + t2);
		game::self ().set (&qfields::ad_meleeattack, t0);
		// self.lefty = rint(1 - self.lefty);
		F(OFS_RETURN) = qbi::rint(1.0f - E(G->self)->lefty);
		game::self ().set (&qfields::lefty, F(OFS_RETURN));
	}
	// ad_ai_run(8);
	qc::ad_ai_run(8.0f);
	// };
}

// ad/ad_mon_wraith.qc:87
void ad_wraith_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run2, 3);
	// void() ad_wraith_run2 =[ $stand4, ad_wraith_run3 ] {ad_ai_run(7);};
	QCPP_STATE(4.0f, G->ad_wraith_run3);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(588117, 1, qct::ad_ai_run);
}

// ad/ad_mon_wraith.qc:88
void ad_wraith_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run3, 3);
	// void() ad_wraith_run3 =[ $stand5, ad_wraith_run3 ] {ad_ai_run(7);};
	QCPP_STATE(5.0f, G->ad_wraith_run3);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(588121, 1, qct::ad_ai_run);
}

// ad/ad_mon_wraith.qc:89
void ad_wraith_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run4, 3);
	// void() ad_wraith_run4 =[ $stand6, ad_wraith_run3 ] {ad_ai_run(6);};
	QCPP_STATE(6.0f, G->ad_wraith_run3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(588125, 1, qct::ad_ai_run);
}

// ad/ad_mon_wraith.qc:90
void ad_wraith_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run5, 3);
	// void() ad_wraith_run5 =[ $stand7, ad_wraith_run3 ] {ad_ai_run(6);};
	QCPP_STATE(7.0f, G->ad_wraith_run3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(588129, 1, qct::ad_ai_run);
}

// ad/ad_mon_wraith.qc:91
void ad_wraith_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run6, 3);
	// void() ad_wraith_run6 =[ $stand8, ad_wraith_run3 ] {ad_ai_run(5);};
	QCPP_STATE(8.0f, G->ad_wraith_run3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(588133, 1, qct::ad_ai_run);
}

// ad/ad_mon_wraith.qc:92
void ad_wraith_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run7, 3);
	// void() ad_wraith_run7 =[ $stand9, ad_wraith_run3 ] {ad_ai_run(5);};
	QCPP_STATE(9.0f, G->ad_wraith_run3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(588137, 1, qct::ad_ai_run);
}

// ad/ad_mon_wraith.qc:93
void ad_wraith_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run8, 3);
	// void() ad_wraith_run8 =[ $stand10, ad_wraith_run3 ] {ad_ai_run(4);};
	QCPP_STATE(10.0f, G->ad_wraith_run3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(588141, 1, qct::ad_ai_run);
}

// ad/ad_mon_wraith.qc:94
void ad_wraith_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run9, 3);
	// void() ad_wraith_run9 =[ $stand11, ad_wraith_run3 ] {ad_ai_run(8);};
	QCPP_STATE(11.0f, G->ad_wraith_run3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(588145, 1, qct::ad_ai_run);
}

// ad/ad_mon_wraith.qc:95
void ad_wraith_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run10, 3);
	// void() ad_wraith_run10 =[ $stand12, ad_wraith_run3 ] {ad_ai_run(8);};
	QCPP_STATE(12.0f, G->ad_wraith_run3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(588149, 1, qct::ad_ai_run);
}

// ad/ad_mon_wraith.qc:101
void ad_wraith_create_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_create_attachment, 2);
	const Ent self = game::self ();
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
		// self.ad_attachment.mdl = ad_MODEL_PROJ_WBALL;
		Ent (self->ad_attachment).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WBALL));
		// self.ad_attachment.alpha = 0.85;
		Ent (self->ad_attachment).set (&qfields::alpha, 0.850000024f);
	}
	// if (!self.ad_attachment2) {
	if (!self->ad_attachment2)
	{
		// self.ad_attachment2 = spawn();
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_attachment2, Ent (I(OFS_RETURN)));
		// self.ad_attachment2.owner = self;
		Ent (self->ad_attachment2).set (&qfields::owner, G->self);
		// self.ad_attachment2.ad_classtype = ad_CT_ATTACHMENT;
		Ent (self->ad_attachment2).set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment2.mdl = ad_MODEL_PROJ_WBALL;
		Ent (self->ad_attachment2).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WBALL));
		// self.ad_attachment2.alpha = 0.85;
		Ent (self->ad_attachment2).set (&qfields::alpha, 0.850000024f);
	}
	// if (!self.ad_attachment3) {
	if (!self->ad_attachment3)
	{
		// self.ad_attachment3 = spawn();
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_attachment3, Ent (I(OFS_RETURN)));
		// self.ad_attachment3.owner = self;
		Ent (self->ad_attachment3).set (&qfields::owner, G->self);
		// self.ad_attachment3.ad_classtype = ad_CT_ATTACHMENT;
		Ent (self->ad_attachment3).set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment3.mdl = self.ad_weaponglow;
		Ent (self->ad_attachment3).set (&qfields::mdl, self->ad_weaponglow);
		// self.ad_attachment3.alpha = 0.5;
		Ent (self->ad_attachment3).set (&qfields::alpha, 0.5f);
	}
	// };
}

// ad/ad_mon_wraith.qc:128
void ad_wraith_finish_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_finish_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		Ent (self->ad_attachment).set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// setmodel(self.ad_attachment2, "");
		QBUILTIN(qb::setmodel, self->ad_attachment2.bits (), QSTR(53425, ""));
		// self.ad_attachment2.state = ad_STATE_OFF;
		Ent (self->ad_attachment2).set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.ad_attachment3) {
	if (self->ad_attachment3)
	{
		// setmodel(self.ad_attachment3, "");
		QBUILTIN(qb::setmodel, self->ad_attachment3.bits (), QSTR(53425, ""));
		// self.ad_attachment3.state = ad_STATE_OFF;
		Ent (self->ad_attachment3).set (&qfields::state, G->VR_ATT_DAGGER_);
		// self.ad_attachment3.velocity = '0 0 0';
		Ent (self->ad_attachment3).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// };
}

// ad/ad_mon_wraith.qc:146
void ad_wraith_remove_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_remove_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		Ent (self->ad_attachment).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// self.ad_attachment2.think = ad_SUB_Remove;
		Ent (self->ad_attachment2).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment2.nextthink = time + 0.1;
		Ent (self->ad_attachment2).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (self.ad_attachment3) {
	if (self->ad_attachment3)
	{
		// self.ad_attachment3.think = ad_SUB_Remove;
		Ent (self->ad_attachment3).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment3.nextthink = time + 0.1;
		Ent (self->ad_attachment3).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_wraith.qc:166
void ad_debuff_fade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_debuff_fade, 9);
	const Ent self = game::self ();
	// self.alpha = 0.5 - ((time - self.ltime) / 0.5);
	self.set (&qfields::alpha, 0.5f - ((G->time - self->ltime) / 0.5f));
	// if (self.alpha < 0.2) {
	if (self->alpha < 0.200000003f)
	{
		// self.alpha = 0;
		self.set (&qfields::alpha, 0.0f);
		// self.modelindex = 0;  // Make sure no model
		self.set (&qfields::modelindex, 0.0f);
		// self.model = "";   // hide model
		self.set (&qfields::model, game::Str (QSTR(53425, "")));
		// self.think = ad_SUB_Remove;
		self.set (&qfields::think, G->ad_SUB_Remove);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// self.nextthink = time + ad_FADEDEBUFF_TIME;
	self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// };
}

// ad/ad_mon_wraith.qc:184
void ad_wraith_debuff_chunk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_chunk, 9);
	const Ent self = game::self ();
	// self.think = ad_debuff_fade;
	self.set (&qfields::think, G->ad_debuff_fade);
	// self.nextthink = time + ad_FADEDEBUFF_TIME;
	self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// self.ltime = self.nextthink;
	self.set (&qfields::ltime, self->nextthink);
	// };
}

// ad/ad_mon_wraith.qc:194
void ad_wraith_debuff_shrink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_shrink, 7);
	const Ent self = game::self ();
	// self.lip = self.frame - 1;
	self.set (&qfields::lip, self->frame - 1.0f);
	// if (self.lip < 0) ad_wraith_debuff_chunk();
	if (self->lip < 0.0f)
	{
		qc::ad_wraith_debuff_chunk();
		// };
		return;
	}
	// self.frame = self.lip;
	self.set (&qfields::frame, self->lip);
	// self.think = ad_wraith_debuff_shrink;
	self.set (&qfields::think, G->ad_wraith_debuff_shrink);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_wraith.qc:215
void ad_wraith_fire_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_fire_touch, 3);
	const Ent self = game::self ();
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E(G->other)->solid == G->TRUE_)
	{
		return;
	}
	// if (other.ad_classtype == ad_CT_TEMPSTREAM) return;
	if (E(G->other)->ad_classtype == G->ad_CT_TEMPSTREAM)
	{
		return;
	}
	// if (other.health > 0) return;
	if (E(G->other)->health > 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// self.ad_attack_finished = time + 1;
	self.set (&qfields::ad_attack_finished, G->time + 1.0f);
	// self.modelindex = 0;  // Make sure no model
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";   // hide model
	self.set (&qfields::model, game::Str (QSTR(53425, "")));
	// self.think = ad_SUB_Remove;
	self.set (&qfields::think, G->ad_SUB_Remove);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_wraith.qc:230
void ad_wraith_fire_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_fire_think, 3);
	const Ent self = game::self ();
	float t0, t1;
	// self.velocity_z = self.velocity_z + 10 + (random() * 20);
	t0 = self->velocity.z + 10.0f;
	t1 = qbi::random() * 20.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::velocity_z, 588346, t0);
	// self.velocity = self.velocity - (self.velocity * 0.125);
	self.set (&qfields::velocity, self->velocity - (self->velocity * 0.125f));
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (self.frame > self.count) ad_SUB_Remove();
	if (self->frame > self->count)
	{
		qc::ad_SUB_Remove();
		// };
		return;
	}
	// else self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_wraith.qc:242
void ad_wraith_debuff_explode (glm::vec3 ad_start_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_explode, 2);
	float ad_fire_loop, t2;
	glm::vec3 ad_fire_angles, ad_org, ad_dir;
	// ad_fire_loop = 0;
	ad_fire_loop = 0.0f;
	// ad_fire_angles = '0 0 0';
	ad_fire_angles = glm::vec3(0.0f, 0.0f, 0.0f);
	// while (ad_fire_loop < 360) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_fire_loop < 360.0f)) break;
		// ad_newmis = spawn();
		G->ad_newmis = Ent (QBUILTINI(qb::spawn));
		// ad_newmis.ad_classtype = ad_CT_TEMPSTREAM;
		Ent (G->ad_newmis).set (&qfields::ad_classtype, G->ad_CT_TEMPSTREAM);
		// ad_newmis.movetype = ad_MOVETYPE_FLY;  // Fly, no gravity
		Ent (G->ad_newmis).set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// ad_newmis.solid = ad_SOLID_TRIGGER;
		Ent (G->ad_newmis).set (&qfields::solid, G->TRUE_);
		// setmodel(ad_newmis, ad_SBURST_FLAME);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_FLAME);
		// ad_org = ad_start_org;
		ad_org = ad_start_org;
		// ad_org_z = ad_org_z + (ad_crandom() * 24);
		t2 = qc::ad_crandom() * 24.0f;
		ad_org.z = ad_org.z + t2;
		// setorigin(ad_newmis, ad_org);
		QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
		// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_fire_angles_y = ad_fire_loop;
		ad_fire_angles.y = ad_fire_loop;
		// makevectors(ad_fire_angles);
		QBUILTIN(qb::makevectors, ad_fire_angles);
		// ad_dir = ad_vecrand(0,50,ad_FALSE);
		ad_dir = qc::ad_vecrand(0.0f, 50.0f, G->cVR_OffHand);
		// ad_dir = ad_dir + (v_forward * (400 + random() * 50));
		t2 = qbi::random() * 50.0f;
		ad_dir = ad_dir + (G->v_forward * (400.0f + t2));
		// ad_newmis.velocity = ad_dir;
		Ent (G->ad_newmis).set (&qfields::velocity, ad_dir);
		// ad_newmis.count = 6;
		Ent (G->ad_newmis).set (&qfields::count, 6.0f);
		// ad_newmis.frame = rint(random()*2);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 2.0f);
		Ent (G->ad_newmis).set (&qfields::frame, F(OFS_RETURN));
		// if (ad_engine == ad_ENG_DPEXT) ad_newmis.effects = ad_newmis.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			Ent (G->ad_newmis).set (&qfields::effects, E(G->ad_newmis)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// ad_newmis.think = ad_wraith_fire_think;
		Ent (G->ad_newmis).set (&qfields::think, G->ad_wraith_fire_think);
		// ad_newmis.touch = ad_wraith_fire_touch;
		Ent (G->ad_newmis).set (&qfields::touch, G->ad_wraith_fire_touch);
		// ad_newmis.nextthink = time + 0.1;
		Ent (G->ad_newmis).set (&qfields::nextthink, G->time + 0.100000001f);
		// ad_fire_loop = ad_fire_loop + rint(random()*15);
		ad_fire_loop = ad_fire_loop + qbi::rint(qbi::random() * 15.0f);
	}
	// }
	// };
}

// ad/ad_mon_wraith.qc:282
void ad_wraith_debuff_trail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_trail, 2);
	float ad_tdist, ad_tloop, ad_tcount, ad_tpc, t0;
	int ad_tent;
	glm::vec3 ad_org, ad_orgofs, ad_dir, ad_tvec, ad_tang, v0;
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_orgofs = '52 4 6';
	ad_orgofs = glm::vec3(52.0f, 4.0f, 6.0f);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// ad_tvec = ad_SUB_orgEnemyTarget() - ad_org;
	ad_tvec = qc::ad_SUB_orgEnemyTarget() - ad_org;
	// ad_dir = normalize(ad_tvec);
	ad_dir = qbi::normalize(ad_tvec);
	// ad_tang = vectoangles(ad_dir);
	ad_tang = QBUILTINV(qb::vectoangles, ad_dir);
	// ad_tpc = pointcontents(ad_org);
	ad_tpc = QBUILTINF(qb::pointcontents, ad_org);
	// if (ad_tpc == ad_CONTENT_SOLID || ad_tpc == ad_CONTENT_SKY) return;
	if ((ad_tpc == G->CONTENT_SOLID_) || (ad_tpc == G->CONTENT_SKY_))
	{
		return;
	}
	// ad_tpc = pointcontents(ad_org+(ad_dir*16));
	ad_tpc = QBUILTINF(qb::pointcontents, ad_org + (ad_dir * 16.0f));
	// if (ad_tpc == ad_CONTENT_SOLID || ad_tpc == ad_CONTENT_SKY) return;
	if ((ad_tpc == G->CONTENT_SOLID_) || (ad_tpc == G->CONTENT_SKY_))
	{
		return;
	}
	// traceline(ad_org, ad_SUB_orgEnemyTarget(), ad_FALSE, self);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	QBUILTIN(qb::traceline, ad_org, QV(OFS_RETURN), G->cVR_OffHand, G->self);
	// ad_tdist = trace_fraction * vlen(ad_tvec);
	ad_tdist = G->trace_fraction * qbi::vlen(ad_tvec);
	// if (ad_tdist < 32) return;
	if (ad_tdist < 32.0f)
	{
		return;
	}
	// ad_tloop = ad_tdist / 32;
	ad_tloop = ad_tdist / 32.0f;
	// ad_tcount = 0;
	ad_tcount = 0.0f;
	// if (trace_ent.flags & ad_FL_CLIENT) {
	if ((float)((int)E(G->trace_ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.owner = self; // Fix for T_damage inside ApplyFireDmg
		game::self ().set (&qfields::owner, G->self);
		// ad_ApplyFireDmg(ad_SUB_entEnemyTarget(), ad_DAMAGE_PYROWRAITH, ad_DAMAGE_PYROWRAITH);
		F(OFS_PARM0) = QF(qc::ad_SUB_entEnemyTarget());
		F(OFS_PARM1) = G->VR_MELEE_JUMP_;
		F(OFS_PARM2) = G->VR_MELEE_JUMP_;
		QCPP_CALL(588491, 3, qct::ad_ApplyFireDmg);
		// else if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE))
	}
	else
	{
		t0 = qc::ad_ai_foundbreakable(G->self.ofs (), G->trace_ent.ofs (), G->cVR_OffHand) != 0.0f;
		if (QI(t0))
		{
			// ad_T_Damage (trace_ent, self, self, 100, ad_DAMARMOR);
			qc::ad_T_Damage(G->trace_ent.ofs (), G->self.ofs (), G->self.ofs (), 100.0f, G->TRUE_);
		}
		// while(ad_tcount < ad_tloop) {
	}
	for (;;)
	{
		frame.loop (2);
		if (!(ad_tcount < ad_tloop)) break;
		// ad_tvec = ad_org + (ad_dir* (16 + ad_tcount*32) );
		ad_tvec = ad_org + (ad_dir * (16.0f + (ad_tcount * 32.0f)));
		// ad_tent = spawn();
		ad_tent = QBUILTINI(qb::spawn);
		// ad_tent.owner = self;
		Ent (ad_tent).set (&qfields::owner, G->self);
		// ad_tent.ad_classtype = ad_CT_PROJ_WBOLT;
		Ent (ad_tent).set (&qfields::ad_classtype, G->ad_CT_PROJ_WBOLT);
		// setsize (ad_tent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, ad_tent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_tent.movetype = ad_MOVETYPE_FLYMISSILE; // Needs to float up
		Ent (ad_tent).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// ad_tent.solid = ad_SOLID_NOT;
		Ent (ad_tent).set (&qfields::solid, 0.0f);
		// setmodel(ad_tent, ad_MODEL_PROJ_WTRAIL);
		QBUILTIN(qb::setmodel, ad_tent, G->ad_MODEL_PROJ_WTRAIL);
		// setorigin(ad_tent, ad_tvec);
		QBUILTIN(qb::setorigin, ad_tent, ad_tvec);
		// ad_tent.velocity = -v_up*5; // Slowly drift up to create trail particles
		Ent (ad_tent).set (&qfields::velocity, (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * 5.0f);
		// ad_tent.angles = ad_tang;   // Rotate segment into place
		Ent (ad_tent).set (&qfields::angles, ad_tang);
		// ad_tent.frame = 2;    // Fast rotate animation group
		Ent (ad_tent).set (&qfields::frame, 2.0f);
		// ad_tent.skin = 3;    // Flame yellow/red
		Ent (ad_tent).set (&qfields::skin, 3.0f);
		// ad_tcount = ad_tcount + 1;  // Next segment
		ad_tcount = ad_tcount + 1.0f;
		// ad_tent.think = ad_wraith_debuff_chunk;
		Ent (ad_tent).set (&qfields::think, G->ad_wraith_debuff_chunk);
		// ad_tent.nextthink = time + (ad_tcount *0.05);
		Ent (ad_tent).set (&qfields::nextthink, G->time + (ad_tcount * 0.0500000007f));
	}
	// }
	// self.ad_finaldest = ad_tvec+(ad_dir *16);
	game::self ().set (&qfields::ad_finaldest, ad_tvec + (ad_dir * 16.0f));
	// ad_tent = spawn();
	ad_tent = QBUILTINI(qb::spawn);
	// ad_tent.owner = self;
	Ent (ad_tent).set (&qfields::owner, G->self);
	// ad_tent.ad_classtype = ad_CT_PROJ_WBOLT;
	Ent (ad_tent).set (&qfields::ad_classtype, G->ad_CT_PROJ_WBOLT);
	// setsize (ad_tent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_tent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_tent.movetype = ad_MOVETYPE_FLYMISSILE;// Needs to float upward
	Ent (ad_tent).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// ad_tent.solid = ad_SOLID_NOT;
	Ent (ad_tent).set (&qfields::solid, 0.0f);
	// setmodel(ad_tent, ad_MODEL_PROJ_WBALL); // Initial ball
	QBUILTIN(qb::setmodel, ad_tent, G->ad_MODEL_PROJ_WBALL);
	// setorigin(ad_tent, self.ad_finaldest); // Move ball to end of final segment
	QBUILTIN(qb::setorigin, ad_tent, E(G->self)->ad_finaldest);
	// ad_tent.velocity = -v_up*5;   // Slowly drift upwards
	Ent (ad_tent).set (&qfields::velocity, (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * 5.0f);
	// ad_tent.avelocity = '100 100 100';  // Slight rotation on all axis
	Ent (ad_tent).set (&qfields::avelocity, glm::vec3(100.0f, 100.0f, 100.0f));
	// ad_tent.frame = 6;      // Start really large
	Ent (ad_tent).set (&qfields::frame, 6.0f);
	// ad_tent.skin = ad_BALL_DEBUFF_COL2;
	Ent (ad_tent).set (&qfields::skin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_tent.think = ad_wraith_debuff_shrink; // Animate manually
	Ent (ad_tent).set (&qfields::think, G->ad_wraith_debuff_shrink);
	// ad_tent.nextthink = time + 0.1;
	Ent (ad_tent).set (&qfields::nextthink, G->time + 0.100000001f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION); // hard coded explosion
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_finaldest_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->ad_finaldest.x);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_finaldest_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->ad_finaldest.y);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_finaldest_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->ad_finaldest.z);
	// sound(ad_tent, ad_CHAN_WEAPON, "drole/r_explode.wav", 1, ad_ATTN_NORM);
	qc::sound(ad_tent, G->TRUE_, QSTR(67647, "drole/r_explode.wav"), 1.0f, G->TRUE_);
	// ad_wraith_debuff_explode(self.ad_finaldest);
	qc::ad_wraith_debuff_explode(E(G->self)->ad_finaldest);
	// };
}

// ad/ad_mon_wraith.qc:388
void ad_wraith_debuffball (int ad_handent, glm::vec3 ad_orgofs, glm::vec3 ad_orgside, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuffball, 2);
	const Ent self = game::self ();
	glm::vec3 ad_org, v0;
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// ad_handent.state = ad_STATE_ON;
		Ent (ad_handent).set (&qfields::state, G->TRUE_);
		// setorigin(ad_handent, self.origin);
		QBUILTIN(qb::setorigin, ad_handent, self->origin);
		// setmodel(ad_handent, ad_handent.mdl);
		QBUILTIN(qb::setmodel, ad_handent, E(ad_handent)->mdl.bits ());
		// setsize (ad_handent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, ad_handent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_handent.movetype = ad_MOVETYPE_NONE;
		Ent (ad_handent).set (&qfields::movetype, 0.0f);
		// ad_handent.solid = ad_SOLID_NOT;
		Ent (ad_handent).set (&qfields::solid, 0.0f);
		// ad_handent.skin = ad_BALL_DEBUFF_COL1;
		Ent (ad_handent).set (&qfields::skin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// ad_org = self.origin + v_forward*ad_orgofs_x + ad_orgside*ad_orgofs_y + v_up*ad_orgofs_z;
	v0 = self->origin + (G->v_forward * ad_orgofs.x);
	v0 = v0 + (ad_orgside * ad_orgofs.y);
	ad_org = v0 + (G->v_up * ad_orgofs.z);
	// setorigin(ad_handent, ad_org);
	QBUILTIN(qb::setorigin, ad_handent, ad_org);
	// ad_handent.angles_y = rint(random()*359);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(ad_handent, fld::angles_y, 588645, F(OFS_RETURN));
	// ad_handent.frame = ad_dbframe;
	Ent (ad_handent).set (&qfields::frame, ad_dbframe);
	// };
}

// ad/ad_mon_wraith.qc:411
void ad_wraith_debuff (glm::vec3 ad_orgofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// self.ad_pain_finished = time + 1.1;
		self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
		// sound (self, ad_CHAN_WEAPON, "wraith/attack1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69619, "wraith/attack1.wav"), 1.0f, G->TRUE_);
		// setorigin(self.ad_attachment3, self.origin);
		QBUILTIN(qb::setorigin, self->ad_attachment3.bits (), self->origin);
		// setmodel(self.ad_attachment3, self.ad_attachment3.mdl);
		QBUILTIN(qb::setmodel, self->ad_attachment3.bits (), E(self->ad_attachment3)->mdl.bits ());
		// setsize (self.ad_attachment3, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment3.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment3.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment3).set (&qfields::movetype, 0.0f);
		// self.ad_attachment3.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment3).set (&qfields::solid, 0.0f);
	}
	// self.skin = self.ad_exactskin + 1;
	self.set (&qfields::skin, self->ad_exactskin + 1.0f);
	// self.alpha = ad_WRAITH_ALPHAFIRE;
	self.set (&qfields::alpha, G->TRUE_);
	// ad_particle_explode(self.origin, 20, 2, self.ad_part_style, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode(self->origin, 20.0f, 2.0f, self->ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// self.ad_attachment3.angles = self.angles;
	Ent (self->ad_attachment3).set (&qfields::angles, self->angles);
	// self.ad_attachment3.frame = self.frame;
	Ent (self->ad_attachment3).set (&qfields::frame, self->frame);
	// self.ad_attachment3.velocity = self.velocity;
	Ent (self->ad_attachment3).set (&qfields::velocity, self->velocity);
	// self.ad_attachment3.alpha = 0.1 + random()*0.5;
	t0 = self->ad_attachment3.bits ();
	t1 = QI(qbi::random() * 0.5f);
	Ent (QI(t0)).set (&qfields::alpha, 0.100000001f + QF(t1));
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_wraith_debuffball(self.ad_attachment, ad_orgofs, v_right, ad_dbframe);
	qc::ad_wraith_debuffball(QI(self->ad_attachment.bits ()), ad_orgofs, G->v_right, ad_dbframe);
	// ad_wraith_debuffball(self.ad_attachment2, ad_orgofs, -v_right, ad_dbframe);
	qc::ad_wraith_debuffball(QI(self->ad_attachment2.bits ()), ad_orgofs, glm::vec3(0.0f, 0.0f, 0.0f) - G->v_right, ad_dbframe);
	// };
}

// ad/ad_mon_wraith.qc:454
void ad_wraith_debuff1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff1, 2);
	// void() ad_wraith_debuff1 =[ $magicA1, ad_wraith_magicA2 ] {ad_ai_face();};
	QCPP_STATE(13.0f, G->ad_wraith_magicA2);
	QCPP_CALL(588728, 0, qct::ad_ai_face);
}

// ad/ad_mon_wraith.qc:455
void ad_wraith_magicA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA2, 2);
	// void() ad_wraith_magicA2 =[ $magicA2, ad_wraith_magicA3 ] {ad_ai_face();};
	QCPP_STATE(14.0f, G->ad_wraith_magicA3);
	QCPP_CALL(588731, 0, qct::ad_ai_face);
}

// ad/ad_mon_wraith.qc:456
void ad_wraith_magicA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA3, 4);
	// void() ad_wraith_magicA3 =[ $magicA3, ad_wraith_magicA4 ] {ad_wraith_debuff('30 32 8',0);};
	QCPP_STATE(15.0f, G->ad_wraith_magicA4);
	QSETV(OFS_PARM0, glm::vec3(30.0f, 32.0f, 8.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(588736, 2, qct::ad_wraith_debuff);
}

// ad/ad_mon_wraith.qc:457
void ad_wraith_magicA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA4, 4);
	// void() ad_wraith_magicA4 =[ $magicA4, ad_wraith_magicA5 ] {ad_wraith_debuff('14 46 20',1);};
	QCPP_STATE(16.0f, G->ad_wraith_magicA5);
	QSETV(OFS_PARM0, glm::vec3(14.0f, 46.0f, 20.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(588741, 2, qct::ad_wraith_debuff);
}

// ad/ad_mon_wraith.qc:458
void ad_wraith_magicA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA5, 4);
	// void() ad_wraith_magicA5 =[ $magicA5, ad_wraith_magicA6 ] {ad_wraith_debuff('-6 46 28',2);};
	QCPP_STATE(17.0f, G->ad_wraith_magicA6);
	QSETV(OFS_PARM0, glm::vec3(-6.0f, 46.0f, 28.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(588746, 2, qct::ad_wraith_debuff);
}

// ad/ad_mon_wraith.qc:459
void ad_wraith_magicA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA6, 4);
	// void() ad_wraith_magicA6 =[ $magicA6, ad_wraith_magicA7 ] {ad_wraith_debuff('-12 40 28',3);};
	QCPP_STATE(18.0f, G->ad_wraith_magicA7);
	QSETV(OFS_PARM0, glm::vec3(-12.0f, 40.0f, 28.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(588751, 2, qct::ad_wraith_debuff);
}

// ad/ad_mon_wraith.qc:460
void ad_wraith_magicA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA7, 4);
	// void() ad_wraith_magicA7 =[ $magicA7, ad_wraith_magicA8 ] {ad_wraith_debuff('0 46 30',3);};
	QCPP_STATE(19.0f, G->ad_wraith_magicA8);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 46.0f, 30.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(588756, 2, qct::ad_wraith_debuff);
}

// ad/ad_mon_wraith.qc:461
void ad_wraith_magicA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA8, 4);
	// void() ad_wraith_magicA8 =[ $magicA8, ad_wraith_magicA9 ] {ad_wraith_debuff('16 42 24',4);};
	QCPP_STATE(20.0f, G->ad_wraith_magicA9);
	QSETV(OFS_PARM0, glm::vec3(16.0f, 42.0f, 24.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(588761, 2, qct::ad_wraith_debuff);
}

// ad/ad_mon_wraith.qc:462
void ad_wraith_magicA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA9, 4);
	// void() ad_wraith_magicA9 =[ $magicA9, ad_wraith_magicA10 ] {ad_wraith_debuff('32 38 20',4);};
	QCPP_STATE(21.0f, G->ad_wraith_magicA10);
	QSETV(OFS_PARM0, glm::vec3(32.0f, 38.0f, 20.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(588766, 2, qct::ad_wraith_debuff);
}

// ad/ad_mon_wraith.qc:463
void ad_wraith_magicA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA10, 4);
	// void() ad_wraith_magicA10 =[ $magicA10, ad_wraith_magicA11 ] {ad_wraith_debuff('48 26 10',5);};
	QCPP_STATE(22.0f, G->ad_wraith_magicA11);
	QSETV(OFS_PARM0, glm::vec3(48.0f, 26.0f, 10.0f));
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(588771, 2, qct::ad_wraith_debuff);
}

// ad/ad_mon_wraith.qc:464
void ad_wraith_magicA11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA11, 4);
	// void() ad_wraith_magicA11 =[ $magicA11, ad_wraith_magicA12 ] {ad_wraith_debuff('52 14 6',5);};
	QCPP_STATE(23.0f, G->ad_wraith_magicA12);
	QSETV(OFS_PARM0, glm::vec3(52.0f, 14.0f, 6.0f));
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(588776, 2, qct::ad_wraith_debuff);
}

// ad/ad_mon_wraith.qc:465
void ad_wraith_magicA12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA12, 4);
	// void() ad_wraith_magicA12 =[ $magicA12, ad_wraith_magicA13 ] {
	QCPP_STATE(24.0f, G->ad_wraith_magicA13);
	// ad_wraith_debuff('52 4 6',6);
	qc::ad_wraith_debuff(glm::vec3(52.0f, 4.0f, 6.0f), 6.0f);
	// ad_wraith_debuff_trail();
	qc::ad_wraith_debuff_trail();
	// self.skin = self.ad_exactskin;
	game::self ().set (&qfields::skin, E(G->self)->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA;
	game::self ().set (&qfields::alpha, G->VR_SLAP_RADIAL_);
	// };
}

// ad/ad_mon_wraith.qc:471
void ad_wraith_magicA13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA13, 2);
	// void() ad_wraith_magicA13 =[ $magicA13, ad_wraith_magicA14 ] {ad_wraith_finish_attachment();};
	QCPP_STATE(25.0f, G->ad_wraith_magicA14);
	QCPP_CALL(588790, 0, qct::ad_wraith_finish_attachment);
}

// ad/ad_mon_wraith.qc:472
void ad_wraith_magicA14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA14, 2);
	// void() ad_wraith_magicA14 =[ $magicA14, ad_wraith_run1 ] {};
	QCPP_STATE(26.0f, G->ad_wraith_run1);
}

// ad/ad_mon_wraith.qc:481
void ad_wraith_nailball (glm::vec3 ad_orgofs, float ad_nbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_nailball, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_nbframe == 0) {
	if (ad_nbframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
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
		// if (self.spawnflags & ad_MON_WRAITH_SPIDERS) self.ad_attachment.skin = ad_BALL_NAIL_COL2;
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			Ent (self->ad_attachment).set (&qfields::skin, G->TRUE_);
			// else self.ad_attachment.skin = ad_BALL_NAIL_COL1;
		}
		else
		{
			Ent (self->ad_attachment).set (&qfields::skin, 0.0f);
			// self.ad_pain_finished = time + 1;
		}
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// sound (self, ad_CHAN_WEAPON, "wraith/attack2.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69647, "wraith/attack2.wav"), 1.0f, G->TRUE_);
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), ad_org);
	// self.ad_attachment.angles_y = rint(random()*359);
	t0 = self->ad_attachment.bits ();
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(QI(t0), fld::angles_y, 588854, F(OFS_RETURN));
	// self.ad_attachment.frame = ad_nbframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_nbframe);
	// };
}

// ad/ad_mon_wraith.qc:514
void ad_wraith_firenails (glm::vec3 ad_boneofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_firenails, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	glm::vec3 ad_org, ad_dir, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ad_attack_speed = ad_SPEED_WRAITHBONE + (ad_skill * ad_SPEED_WBONESKILL);
	self.set (&qfields::ad_attack_speed, G->GH_HOLD_SPEED_ + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_boneofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_boneofs);
	// ad_dir = ad_SUB_orgEnemyTarget() + v_right*(ad_BONEOFFSET*3);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dir = QV(OFS_RETURN) + (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize(ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI(qbi::random() * 25.0f);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_WBONE, t0 + QF(t1));
	// ad_dir = ad_SUB_orgEnemyTarget() - v_right*(ad_BONEOFFSET*3);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dir = QV(OFS_RETURN) - (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize(ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI(qbi::random() * 25.0f);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_WBONE, t0 + QF(t1));
	// ad_dir = ad_SUB_orgEnemyTarget() + v_up*ad_BONEOFFSET;
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dir = QV(OFS_RETURN) + (G->v_up * G->FL_CLIENT_);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize(ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI(qbi::random() * 25.0f);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_WBONE, t0 + QF(t1));
	// ad_dir = ad_SUB_orgEnemyTarget() - v_up*ad_BONEOFFSET;
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dir = QV(OFS_RETURN) - (G->v_up * G->FL_CLIENT_);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize(ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI(qbi::random() * 25.0f);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_WBONE, t0 + QF(t1));
	// };
}

// ad/ad_mon_wraith.qc:542
void ad_wraith_nails1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_nails1, 2);
	// void() ad_wraith_nails1 =[ $magicC1, ad_wraith_magicC2 ] {ad_ai_face();
	QCPP_STATE(40.0f, G->ad_wraith_magicC2);
	QCPP_CALL(588936, 0, qct::ad_ai_face);
	// ad_SUB_AttackFinished(1 + random()); // Fire more frequent
	QCPP_BUILTIN(588937, 0, 7); // random
	F(OFS_PARM0) = 1.0f + F(OFS_RETURN);
	QCPP_CALL(588939, 1, qct::ad_SUB_AttackFinished);
	// };
}

// ad/ad_mon_wraith.qc:545
void ad_wraith_magicC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC2, 2);
	// void() ad_wraith_magicC2 =[ $magicC2, ad_wraith_magicC3 ] {ad_ai_face();};
	QCPP_STATE(41.0f, G->ad_wraith_magicC3);
	QCPP_CALL(588942, 0, qct::ad_ai_face);
}

// ad/ad_mon_wraith.qc:546
void ad_wraith_magicC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC3, 4);
	// void() ad_wraith_magicC3 =[ $magicC3, ad_wraith_magicC4 ] {ad_wraith_nailball('15 33 16',0);};
	QCPP_STATE(42.0f, G->ad_wraith_magicC4);
	QSETV(OFS_PARM0, glm::vec3(15.0f, 33.0f, 16.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(588947, 2, qct::ad_wraith_nailball);
}

// ad/ad_mon_wraith.qc:547
void ad_wraith_magicC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC4, 4);
	// void() ad_wraith_magicC4 =[ $magicC4, ad_wraith_magicC5 ] {ad_wraith_nailball('4 28 24',1);};
	QCPP_STATE(43.0f, G->ad_wraith_magicC5);
	QSETV(OFS_PARM0, glm::vec3(4.0f, 28.0f, 24.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(588952, 2, qct::ad_wraith_nailball);
}

// ad/ad_mon_wraith.qc:548
void ad_wraith_magicC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC5, 4);
	// void() ad_wraith_magicC5 =[ $magicC5, ad_wraith_magicC6 ] {ad_wraith_nailball('-6 20 24',2);};
	QCPP_STATE(44.0f, G->ad_wraith_magicC6);
	QSETV(OFS_PARM0, glm::vec3(-6.0f, 20.0f, 24.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(588957, 2, qct::ad_wraith_nailball);
}

// ad/ad_mon_wraith.qc:549
void ad_wraith_magicC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC6, 4);
	// void() ad_wraith_magicC6 =[ $magicC6, ad_wraith_magicC7 ] {ad_wraith_nailball('-10 16 20',3);};
	QCPP_STATE(45.0f, G->ad_wraith_magicC7);
	QSETV(OFS_PARM0, glm::vec3(-10.0f, 16.0f, 20.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(588962, 2, qct::ad_wraith_nailball);
}

// ad/ad_mon_wraith.qc:550
void ad_wraith_magicC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC7, 4);
	// void() ad_wraith_magicC7 =[ $magicC7, ad_wraith_magicC8 ] {ad_wraith_nailball('6 16 14',4);};
	QCPP_STATE(46.0f, G->ad_wraith_magicC8);
	QSETV(OFS_PARM0, glm::vec3(6.0f, 16.0f, 14.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(588967, 2, qct::ad_wraith_nailball);
}

// ad/ad_mon_wraith.qc:551
void ad_wraith_magicC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC8, 4);
	// void() ad_wraith_magicC8 =[ $magicC8, ad_wraith_magicC9 ] {ad_wraith_nailball('14 16 10',5);};
	QCPP_STATE(47.0f, G->ad_wraith_magicC9);
	QSETV(OFS_PARM0, glm::vec3(14.0f, 16.0f, 10.0f));
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(588972, 2, qct::ad_wraith_nailball);
}

// ad/ad_mon_wraith.qc:552
void ad_wraith_magicC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC9, 4);
	// void() ad_wraith_magicC9 =[ $magicC9, ad_wraith_magicC10 ] {ad_wraith_nailball('54 5 6',6);};
	QCPP_STATE(48.0f, G->ad_wraith_magicC10);
	QSETV(OFS_PARM0, glm::vec3(54.0f, 5.0f, 6.0f));
	F(OFS_PARM1) = 6.0f;
	QCPP_CALL(588977, 2, qct::ad_wraith_nailball);
}

// ad/ad_mon_wraith.qc:553
void ad_wraith_magicC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC10, 2);
	// void() ad_wraith_magicC10 =[ $magicC10, ad_wraith_magicC11 ] {
	QCPP_STATE(49.0f, G->ad_wraith_magicC11);
	// ad_wraith_finish_attachment();
	QCPP_CALL(588980, 0, qct::ad_wraith_finish_attachment);
	// ad_wraith_firenails('60 4 14');
	QSETV(OFS_PARM0, glm::vec3(60.0f, 4.0f, 14.0f));
	QCPP_CALL(588982, 1, qct::ad_wraith_firenails);
	// };
}

// ad/ad_mon_wraith.qc:557
void ad_wraith_magicC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC11, 2);
	// void() ad_wraith_magicC11 =[ $magicC11, ad_wraith_magicC12 ] {ad_monster_idle_sound();};
	QCPP_STATE(50.0f, G->ad_wraith_magicC12);
	QCPP_CALL(588985, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_wraith.qc:558
void ad_wraith_magicC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC12, 2);
	// void() ad_wraith_magicC12 =[ $magicC12, ad_wraith_magicC13 ] {};
	QCPP_STATE(51.0f, G->ad_wraith_magicC13);
}

// ad/ad_mon_wraith.qc:559
void ad_wraith_magicC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC13, 2);
	// void() ad_wraith_magicC13 =[ $magicC13, ad_wraith_magicC14 ] {};
	QCPP_STATE(52.0f, G->ad_wraith_magicC14);
}

// ad/ad_mon_wraith.qc:560
void ad_wraith_magicC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC14, 2);
	// void() ad_wraith_magicC14 =[ $magicC14, ad_wraith_magicC15 ] {ad_ai_face();};
	QCPP_STATE(53.0f, G->ad_wraith_magicC15);
	QCPP_CALL(588992, 0, qct::ad_ai_face);
}

// ad/ad_mon_wraith.qc:561
void ad_wraith_magicC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC15, 2);
	// void() ad_wraith_magicC15 =[ $magicC15, ad_wraith_run1 ] {ad_ai_face();};
	QCPP_STATE(54.0f, G->ad_wraith_run1);
	QCPP_CALL(588995, 0, qct::ad_ai_face);
}

// ad/ad_mon_wraith.qc:570
void ad_Setup_WraithEgg (glm::vec3 ad_eggofs, float ad_eggframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_WraithEgg, 3);
	const Ent self = game::self ();
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_eggframe == 0) {
	if (ad_eggframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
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
		// self.ad_attachment.skin = ad_BALL_SPIDER_COL1;
		Ent (self->ad_attachment).set (&qfields::skin, G->TRUE_);
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// sound (self, ad_CHAN_WEAPON, "wraith/attack3.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69672, "wraith/attack3.wav"), 1.0f, G->TRUE_);
		// self.skin = self.ad_exactskin + 1;
		self.set (&qfields::skin, self->ad_exactskin + 1.0f);
		// self.alpha = ad_WRAITH_ALPHAFIRE;
		self.set (&qfields::alpha, G->TRUE_);
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_eggofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_eggofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), ad_org);
	// self.ad_attachment.angles = self.angles;
	Ent (self->ad_attachment).set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = ad_eggframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_eggframe);
	// };
}

// ad/ad_mon_wraith.qc:608
void ad_wraith_minion1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_minion1, 2);
	// void() ad_wraith_minion1 =[ $magicB1, ad_wraith_magicB2 ] {ad_ai_face();};
	QCPP_STATE(27.0f, G->ad_wraith_magicB2);
	QCPP_CALL(589060, 0, qct::ad_ai_face);
}

// ad/ad_mon_wraith.qc:609
void ad_wraith_magicB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB2, 4);
	// void() ad_wraith_magicB2 =[ $magicB2, ad_wraith_magicB3 ] {ad_Setup_WraithEgg('20 2 12',0);};
	QCPP_STATE(28.0f, G->ad_wraith_magicB3);
	QSETV(OFS_PARM0, glm::vec3(20.0f, 2.0f, 12.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(589065, 2, qct::ad_Setup_WraithEgg);
}

// ad/ad_mon_wraith.qc:610
void ad_wraith_magicB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB3, 4);
	// void() ad_wraith_magicB3 =[ $magicB3, ad_wraith_magicB4 ] {ad_Setup_WraithEgg('18 2 12',1);};
	QCPP_STATE(29.0f, G->ad_wraith_magicB4);
	QSETV(OFS_PARM0, glm::vec3(18.0f, 2.0f, 12.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(589070, 2, qct::ad_Setup_WraithEgg);
}

// ad/ad_mon_wraith.qc:611
void ad_wraith_magicB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB4, 4);
	// void() ad_wraith_magicB4 =[ $magicB4, ad_wraith_magicB5 ] {ad_Setup_WraithEgg('20 2 12',2);};
	QCPP_STATE(30.0f, G->ad_wraith_magicB5);
	QSETV(OFS_PARM0, glm::vec3(20.0f, 2.0f, 12.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(589075, 2, qct::ad_Setup_WraithEgg);
}

// ad/ad_mon_wraith.qc:612
void ad_wraith_magicB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB5, 4);
	// void() ad_wraith_magicB5 =[ $magicB5, ad_wraith_magicB6 ] {ad_Setup_WraithEgg('18 2 12',3);};
	QCPP_STATE(31.0f, G->ad_wraith_magicB6);
	QSETV(OFS_PARM0, glm::vec3(18.0f, 2.0f, 12.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(589080, 2, qct::ad_Setup_WraithEgg);
}

// ad/ad_mon_wraith.qc:613
void ad_wraith_magicB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB6, 4);
	// void() ad_wraith_magicB6 =[ $magicB6, ad_wraith_magicB7 ] {ad_Setup_WraithEgg('20 2 12',4);};
	QCPP_STATE(32.0f, G->ad_wraith_magicB7);
	QSETV(OFS_PARM0, glm::vec3(20.0f, 2.0f, 12.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(589085, 2, qct::ad_Setup_WraithEgg);
}

// ad/ad_mon_wraith.qc:614
void ad_wraith_magicB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB7, 4);
	// void() ad_wraith_magicB7 =[ $magicB7, ad_wraith_magicB8 ] {ad_Setup_WraithEgg('18 2 12',5);};
	QCPP_STATE(33.0f, G->ad_wraith_magicB8);
	QSETV(OFS_PARM0, glm::vec3(18.0f, 2.0f, 12.0f));
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(589090, 2, qct::ad_Setup_WraithEgg);
}

// ad/ad_mon_wraith.qc:615
void ad_wraith_magicB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB8, 4);
	// void() ad_wraith_magicB8 =[ $magicB8, ad_wraith_magicB9 ] {ad_Setup_WraithEgg('20 2 12',6);};
	QCPP_STATE(34.0f, G->ad_wraith_magicB9);
	QSETV(OFS_PARM0, glm::vec3(20.0f, 2.0f, 12.0f));
	F(OFS_PARM1) = 6.0f;
	QCPP_CALL(589095, 2, qct::ad_Setup_WraithEgg);
}

// ad/ad_mon_wraith.qc:616
void ad_wraith_magicB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB9, 7);
	const Ent self = game::self ();
	// void() ad_wraith_magicB9 =[ $magicB9, ad_wraith_magicB10 ] {
	QCPP_STATE(35.0f, G->ad_wraith_magicB10);
	// self.skin = self.ad_exactskin; // Not glowing anymore
	self.set (&qfields::skin, self->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA; // Fade out
	self.set (&qfields::alpha, G->VR_SLAP_RADIAL_);
	// ad_wraith_finish_attachment();
	qc::ad_wraith_finish_attachment();
	// ad_Create_Egg('20 2 12');
	qc::ad_Create_Egg(glm::vec3(20.0f, 2.0f, 12.0f));
	// ad_particle_explode(self.origin, 30, 2, self.ad_part_style, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode(self->origin, 30.0f, 2.0f, self->ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// };
}

// ad/ad_mon_wraith.qc:625
void ad_wraith_magicB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB10, 2);
	// void() ad_wraith_magicB10 =[ $magicB10, ad_wraith_magicB11 ] {};
	QCPP_STATE(36.0f, G->ad_wraith_magicB11);
}

// ad/ad_mon_wraith.qc:626
void ad_wraith_magicB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB11, 2);
	// void() ad_wraith_magicB11 =[ $magicB11, ad_wraith_magicB12 ] {};
	QCPP_STATE(37.0f, G->ad_wraith_magicB12);
}

// ad/ad_mon_wraith.qc:627
void ad_wraith_magicB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB12, 2);
	// void() ad_wraith_magicB12 =[ $magicB12, ad_wraith_magicB13 ] {ad_ai_face();};
	QCPP_STATE(38.0f, G->ad_wraith_magicB13);
	QCPP_CALL(589118, 0, qct::ad_ai_face);
}

// ad/ad_mon_wraith.qc:628
void ad_wraith_magicB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB13, 2);
	// void() ad_wraith_magicB13 =[ $magicB13, ad_wraith_run1 ] {ad_ai_face();};
	QCPP_STATE(39.0f, G->ad_wraith_run1);
	QCPP_CALL(589121, 0, qct::ad_ai_face);
}

// ad/ad_mon_wraith.qc:632
void ad_wraith_magic ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magic, 1);
	const Ent self = game::self ();
	float t0, t1;
	int ad_truetarg, ad_miniondef;
	// ad_wraith_create_attachment();
	qc::ad_wraith_create_attachment();
	// ad_truetarg = ad_SUB_entEnemyTarget();
	ad_truetarg = qc::ad_SUB_entEnemyTarget();
	// if (self.spawnflags & ad_MON_WRAITH_SPIDERS && !self.ad_minion_active) {
	t0 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !self->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_wraithminion");
		ad_miniondef = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57130, "monster_wraithminion"));
		// if (ad_miniondef.ad_classtype == ad_CT_CACHESPIDER) ad_setup_minionsupport();
		if (E(ad_miniondef)->ad_classtype == G->ad_CT_CACHESPIDER)
		{
			qc::ad_setup_minionsupport();
			// else {
			// dprint("\b[WRAITH]\b Cannot find spider template!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(69679, "........ Cannot find spider template!\n"));
			// self.spawnflags = self.spawnflags - ad_MON_WRAITH_SPIDERS;
			self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.ad_poisonous = ad_FALSE;
			self.set (&qfields::ad_poisonous, 0.0f);
			// if (self.spawnflags & ad_MON_WRAITH_SCORPIONS && !self.ad_minion_active) {
		}
	}
	t0 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !self->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_wraithminion2");
		ad_miniondef = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57131, "monster_wraithminion2"));
		// if (ad_miniondef.ad_classtype == ad_CT_CACHESCORPION) ad_setup_minionsupport();
		if (E(ad_miniondef)->ad_classtype == G->ad_CT_CACHESCORPION)
		{
			qc::ad_setup_minionsupport();
			// else {
			// dprint("\b[WRAITH]\b Cannot find scorpion template!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(69680, "........ Cannot find scorpion template!\n"));
			// self.spawnflags = self.spawnflags - ad_MON_WRAITH_SCORPIONS;
			t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 589174));
			QCPP_STOREP(QI(t1), QI(self->spawnflags - G->VR_ATT_DAGGER_));
			// if (ad_truetarg.flags & ad_FL_CLIENT) {
		}
	}
	if ((float)((int)E(ad_truetarg)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.spawnflags & (ad_MON_WRAITH_SPIDERS | ad_MON_WRAITH_SCORPIONS)) {
		if ((float)((int)self->spawnflags & (int)6.0f) != 0.0f)
		{
			// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
			F(OFS_RETURN) = qc::ad_range_distance(QI(self->enemy.bits ()), G->TRUE_);
			self.set (&qfields::ad_enemydist, F(OFS_RETURN));
			// if (self.ad_minion_baseattack > 0 && self.ad_enemydist < ad_MON_RANGE_MELEE) ad_wraith_nails1();
			t0 = self->ad_minion_baseattack > 0.0f;
			if (QI(t0))
			{
				t1 = self->ad_enemydist < G->TOOCLOSE_CHARMER_DISTANCE_;
			}
			if (t0 && t1)
			{
				qc::ad_wraith_nails1();
				// else {
				// if (ad_query_minionactive(self) == ad_TRUE) ad_wraith_minion1();
			}
			else
			{
				F(OFS_RETURN) = qc::ad_query_minionactive(G->self.ofs ());
				if (F(OFS_RETURN) == G->TRUE_)
				{
					qc::ad_wraith_minion1();
					// else ad_wraith_nails1();
				}
				else
				{
					qc::ad_wraith_nails1();
					// else if (self.ad_attack_speed < time) ad_wraith_debuff1();
				}
			}
		}
		else if (self->ad_attack_speed < G->time)
		{
			qc::ad_wraith_debuff1();
			// else if (ad_truetarg.ad_burning) ad_wraith_nails1();
		}
		else if (E(ad_truetarg)->ad_burning != 0.0f)
		{
			qc::ad_wraith_nails1();
			// else {
			// if (random() < 0.7) ad_wraith_debuff1();
		}
		else
		{
			t0 = qbi::random() < 0.699999988f;
			if (QI(t0))
			{
				qc::ad_wraith_debuff1();
				// else ad_wraith_nails1();
			}
			else
			{
				qc::ad_wraith_nails1();
				// self.ad_attack_speed = ad_LARGE_TIMER;
			}
		}
		self.set (&qfields::ad_attack_speed, G->ad_LARGE_TIMER);
		// };
		return;
	}
	// else ad_wraith_nails1();
	qc::ad_wraith_nails1();
	// };
}

// ad/ad_mon_wraith.qc:691
void ad_wraith_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA1, 2);
	// void() ad_wraith_painA1 = [ $painA1, ad_wraith_painA2 ] {};
	QCPP_STATE(55.0f, G->ad_wraith_painA2);
}

// ad/ad_mon_wraith.qc:692
void ad_wraith_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA2, 2);
	// void() ad_wraith_painA2 = [ $painA2, ad_wraith_painA3 ] {};
	QCPP_STATE(56.0f, G->ad_wraith_painA3);
}

// ad/ad_mon_wraith.qc:693
void ad_wraith_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA3, 2);
	// void() ad_wraith_painA3 = [ $painA3, ad_wraith_painA4 ] {};
	QCPP_STATE(57.0f, G->ad_wraith_painA4);
}

// ad/ad_mon_wraith.qc:694
void ad_wraith_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA4, 2);
	// void() ad_wraith_painA4 = [ $painA4, ad_wraith_painA5 ] {};
	QCPP_STATE(58.0f, G->ad_wraith_painA5);
}

// ad/ad_mon_wraith.qc:695
void ad_wraith_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA5, 2);
	// void() ad_wraith_painA5 = [ $painA5, ad_wraith_painA6 ] {};
	QCPP_STATE(59.0f, G->ad_wraith_painA6);
}

// ad/ad_mon_wraith.qc:696
void ad_wraith_painA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA6, 2);
	// void() ad_wraith_painA6 = [ $painA6, ad_wraith_run1 ] {};
	QCPP_STATE(60.0f, G->ad_wraith_run1);
}

// ad/ad_mon_wraith.qc:700
void ad_wraith_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB1, 2);
	// void() ad_wraith_painB1 = [ $painB1, ad_wraith_painB2 ] {};
	QCPP_STATE(61.0f, G->ad_wraith_painB2);
}

// ad/ad_mon_wraith.qc:701
void ad_wraith_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB2, 2);
	// void() ad_wraith_painB2 = [ $painB2, ad_wraith_painB3 ] {};
	QCPP_STATE(62.0f, G->ad_wraith_painB3);
}

// ad/ad_mon_wraith.qc:702
void ad_wraith_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB3, 2);
	// void() ad_wraith_painB3 = [ $painB3, ad_wraith_painB4 ] {};
	QCPP_STATE(63.0f, G->ad_wraith_painB4);
}

// ad/ad_mon_wraith.qc:703
void ad_wraith_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB4, 2);
	// void() ad_wraith_painB4 = [ $painB4, ad_wraith_painB5 ] {};
	QCPP_STATE(64.0f, G->ad_wraith_painB5);
}

// ad/ad_mon_wraith.qc:704
void ad_wraith_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB5, 2);
	// void() ad_wraith_painB5 = [ $painB5, ad_wraith_painB6 ] {};
	QCPP_STATE(65.0f, G->ad_wraith_painB6);
}

// ad/ad_mon_wraith.qc:705
void ad_wraith_painB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB6, 2);
	// void() ad_wraith_painB6 = [ $painB6, ad_wraith_painB7 ] {};
	QCPP_STATE(66.0f, G->ad_wraith_painB7);
}

// ad/ad_mon_wraith.qc:706
void ad_wraith_painB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB7, 2);
	// void() ad_wraith_painB7 = [ $painB7, ad_wraith_painB8 ] {};
	QCPP_STATE(67.0f, G->ad_wraith_painB8);
}

// ad/ad_mon_wraith.qc:707
void ad_wraith_painB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB8, 2);
	// void() ad_wraith_painB8 = [ $painB8, ad_wraith_painB9 ] {};
	QCPP_STATE(68.0f, G->ad_wraith_painB9);
}

// ad/ad_mon_wraith.qc:708
void ad_wraith_painB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB9, 2);
	// void() ad_wraith_painB9 = [ $painB9, ad_wraith_painB10 ] {};
	QCPP_STATE(69.0f, G->ad_wraith_painB10);
}

// ad/ad_mon_wraith.qc:709
void ad_wraith_painB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB10, 2);
	// void() ad_wraith_painB10 = [ $painB10, ad_wraith_painB11 ] {};
	QCPP_STATE(70.0f, G->ad_wraith_painB11);
}

// ad/ad_mon_wraith.qc:710
void ad_wraith_painB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB11, 2);
	// void() ad_wraith_painB11 = [ $painB11, ad_wraith_run1 ] {};
	QCPP_STATE(71.0f, G->ad_wraith_run1);
}

// ad/ad_mon_wraith.qc:714
void ad_wraith_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_pain, 3);
	const Ent self = game::self ();
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// self.skin = self.ad_exactskin;
	self.set (&qfields::skin, self->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA;
	self.set (&qfields::alpha, G->VR_SLAP_RADIAL_);
	// ad_wraith_finish_attachment();
	qc::ad_wraith_finish_attachment();
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// if (random() < 0.85) ad_wraith_painA1 ();
			t0 = qbi::random() < 0.850000024f;
			if (QI(t0))
			{
				qc::ad_wraith_painA1();
				// else {
				goto s589301;
			}
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_wraith_painB1 ();
			qc::ad_wraith_painB1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_wraith_painB1 ();
			qc::ad_wraith_painB1();
		}
		// };
	}
s589301:
}

// ad/ad_mon_wraith.qc:746
void ad_wraith_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death2, 2);
	// void() ad_wraith_death2 =[ $death2, ad_wraith_death3] {};
	QCPP_STATE(73.0f, G->ad_wraith_death3);
}

// ad/ad_mon_wraith.qc:747
void ad_wraith_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death3, 2);
	// void() ad_wraith_death3 =[ $death3, ad_wraith_death4] {};
	QCPP_STATE(74.0f, G->ad_wraith_death4);
}

// ad/ad_mon_wraith.qc:748
void ad_wraith_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death4, 2);
	// void() ad_wraith_death4 =[ $death4, ad_wraith_death5] {};
	QCPP_STATE(75.0f, G->ad_wraith_death5);
}

// ad/ad_mon_wraith.qc:749
void ad_wraith_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death5, 2);
	// void() ad_wraith_death5 =[ $death5, ad_wraith_death7] {};
	QCPP_STATE(76.0f, G->ad_wraith_death7);
}

// ad/ad_mon_wraith.qc:750
void ad_wraith_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death7, 2);
	// void() ad_wraith_death7 =[ $death7, ad_wraith_death9] {};
	QCPP_STATE(78.0f, G->ad_wraith_death9);
}

// ad/ad_mon_wraith.qc:751
void ad_wraith_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death9, 2);
	// void() ad_wraith_death9 =[ $death9, ad_wraith_death11] {};
	QCPP_STATE(80.0f, G->ad_wraith_death11);
}

// ad/ad_mon_wraith.qc:752
void ad_wraith_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death11, 2);
	// void() ad_wraith_death11 =[ $death11, ad_wraith_death13] {};
	QCPP_STATE(82.0f, G->ad_wraith_death13);
}

// ad/ad_mon_wraith.qc:753
void ad_wraith_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death13, 2);
	// void() ad_wraith_death13 =[ $death13, ad_wraith_death15] {};
	QCPP_STATE(84.0f, G->ad_wraith_death15);
}

// ad/ad_mon_wraith.qc:754
void ad_wraith_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death15, 4);
	// void() ad_wraith_death15 =[ $death15, ad_wraith_death15]
	QCPP_STATE(86.0f, G->ad_wraith_death15);
	// self.max_health = ad_MON_XYGIBVELOCITY;
	game::self ().set (&qfields::max_health, G->CONTENT_SOLID_);
	// ad_monster_ThrowGib();
	qc::ad_monster_ThrowGib();
	// self.origin = self.origin + '0 0 24';
	game::self ().set (&qfields::origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 24.0f));
	// ad_T_RadiusDamage (self, self, ad_DAMAGE_WRAITH, world, ad_IGNORECLASS);
	qc::ad_T_RadiusDamage(G->self.ofs (), G->self.ofs (), G->TOOCLOSE_CHARMER_DISTANCE_, G->world.ofs (), G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// if (ad_ext_dppart)
	if (G->ad_ext_dppart != 0.0f)
	{
		// pointparticles(particleeffectnum(ad_DPP_WRAITHEXPLODE), self.origin, '0 0 0', 1);
		QBUILTIN(qb::particleeffectnum, G->ad_DPP_WRAITHEXPLODE);
		QBUILTIN(qb::pointparticles, F(OFS_RETURN), E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
		// else {
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_TAREXPLOSION); // Hard coded explosion
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
		// sound(self, ad_CHAN_WEAPON, ad_SOUND_REXP3, 1, ad_ATTN_NORM);
	}
	qc::sound(G->self.ofs (), G->TRUE_, G->ad_SOUND_REXP3, 1.0f, G->TRUE_);
	// self.nextthink = ad_LARGE_TIMER;
	game::self ().set (&qfields::nextthink, G->ad_LARGE_TIMER);
	// self.think = ad_SUB_Null;
	game::self ().set (&qfields::think, G->ad_SUB_Null);
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self.ofs ());
	// };
}

// ad/ad_mon_wraith.qc:785
void ad_wraith_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_die, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// sound (self, ad_CHAN_VOICE, "wraith/death1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69681, "wraith/death1.wav"), 1.0f, G->TRUE_);
	// self.skin = self.ad_exactskin;
	game::self ().set (&qfields::skin, E(G->self)->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA;
	game::self ().set (&qfields::alpha, G->VR_SLAP_RADIAL_);
	// ad_wraith_remove_attachment();
	qc::ad_wraith_remove_attachment();
	// self.flags = self.flags | ad_FL_FLY;
	game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->TRUE_));
	// self.movetype = ad_MOVETYPE_FLY;
	game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// ad_wraith_death2();
	qc::ad_wraith_death2();
	// };
}

// ad/ad_mon_wraith.qc:809
void ad_monster_wraith ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_wraith, 1);
	const Ent self = game::self ();
	float t0, t1;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_wraith.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69682, "progs/mon_wraith.mdl")));
	// self.ad_weaponglow = "progs/mon_wraith_glow.mdl";
	self.set (&qfields::ad_weaponglow, game::Str (QSTR(69683, "progs/mon_wraith_glow.mdl")));
	// self.ad_gib1mdl = "progs/gib_wraith1.mdl"; // Forearm
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69684, "progs/gib_wraith1.mdl")));
	// self.ad_gib2mdl = "progs/gib_wraith2.mdl"; // Hand/Claw
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(69685, "progs/gib_wraith2.mdl")));
	// self.ad_gib3mdl = "progs/gib_wraith3.mdl"; // stump?
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(69686, "progs/gib_wraith3.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_weaponglow);  // Glowing halo effect
	QBUILTIN(qb::precache_model, self->ad_weaponglow.bits ());
	// precache_model (ad_MODEL_PROJ_WTRAIL);  // Hitscan blood bolt
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WTRAIL);
	// precache_model (ad_MODEL_PROJ_WBALL);  // ball growing 8 frames
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WBALL);
	// precache_model (ad_MODEL_PROJ_WEGG);  // ball turned into egg
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WEGG);
	// precache_model (ad_MODEL_PROJ_WSHELL);  // Gibs from Egg
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WSHELL);
	// precache_model (ad_MODEL_PROJ_WBONE);  // Bone nails (fire/scorpion)
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WBONE);
	// precache_model (ad_MODEL_PROJ_WPOISON); // Poison nails (spider)
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WPOISON);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
	// self.ad_idle_sound = "wraith/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69687, "wraith/idle1.wav")));
	// self.ad_idle_sound2 = "wraith/idle2.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69688, "wraith/idle2.wav")));
	// self.ad_idle_soundcom = "wraith/idle3.wav";
	self.set (&qfields::ad_idle_soundcom, game::Str (QSTR(69689, "wraith/idle3.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom.bits ());
	// precache_sound ("wraith/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69681, "wraith/death1.wav"));
	// self.ad_pain_sound = "wraith/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69690, "wraith/pain1.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound ("wraith/attack1.wav"); // HITSCAN bolt
	QBUILTIN(qb::precache_sound, QSTR(69619, "wraith/attack1.wav"));
	// precache_sound ("drole/r_explode.wav");
	QBUILTIN(qb::precache_sound, QSTR(67647, "drole/r_explode.wav"));
	// precache_model (ad_SBURST_FLAME);   // Flames
	QBUILTIN(qb::precache_model, G->ad_SBURST_FLAME);
	// precache_sound ("wraith/attack2.wav"); // Nail/Bones
	QBUILTIN(qb::precache_sound, QSTR(69647, "wraith/attack2.wav"));
	// precache_sound ("wraith/attack3.wav"); // Minions
	QBUILTIN(qb::precache_sound, QSTR(69672, "wraith/attack3.wav"));
	// precache_sound ("wraith/bounce.wav"); // Egg bounce
	QBUILTIN(qb::precache_sound, QSTR(67663, "wraith/bounce.wav"));
	// self.ad_sight_sound = "wraith/sight1.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69691, "wraith/sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// if (self.health < 1) self.health = 350;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 350.0f);
	}
	// self.alpha = ad_WRAITH_ALPHA;   // Semi transparent
	self.set (&qfields::alpha, G->VR_SLAP_RADIAL_);
	// self.yaw_speed = 35;    // Can turn really fast
	self.set (&qfields::yaw_speed, 35.0f);
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;    // Not falling apart
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 70;    // High pain threshold
	self.set (&qfields::ad_pain_flinch, 70.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_steptype = ad_FS_FLYING;   // Floating around!
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	}
	// self.frame = 1;      // First frame is never used!
	self.set (&qfields::frame, 1.0f);
	// self.ad_deathstring = " was shattered by a Wraith\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69692, " was shattered by a Wraith\n")));
	// self.ad_attack_offset = '30 2 8';  // Half way point
	self.set (&qfields::ad_attack_offset, glm::vec3(30.0f, 2.0f, 8.0f));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_WraithCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_WraithCheckAttack);
	// self.ad_th_stand = ad_wraith_stand1;
	self.set (&qfields::ad_th_stand, G->ad_wraith_stand1);
	// self.ad_th_walk = ad_wraith_walk1;
	self.set (&qfields::ad_th_walk, G->ad_wraith_walk1);
	// self.ad_th_run = ad_wraith_run1;
	self.set (&qfields::ad_th_run, G->ad_wraith_run1);
	// self.ad_th_missile = ad_wraith_magic;
	self.set (&qfields::ad_th_missile, G->ad_wraith_magic);
	// self.ad_th_pain = ad_wraith_pain;
	self.set (&qfields::ad_th_pain, G->ad_wraith_pain);
	// self.ad_th_die = ad_wraith_die;
	self.set (&qfields::ad_th_die, G->ad_wraith_die);
	// if (self.spawnflags & ad_MON_WRAITH_SCORPIONS && self.spawnflags & ad_MON_WRAITH_SPIDERS)
	t0 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t0 && t1)
	{
		// self.spawnflags = self.spawnflags - ad_MON_WRAITH_SCORPIONS;
		self.set (&qfields::spawnflags, self->spawnflags - G->VR_ATT_DAGGER_);
	}
	// if (self.spawnflags & ad_MON_WRAITH_SCORPIONS) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ad_minion_maxcount < 1) self.ad_minion_maxcount = 3;
		if (self->ad_minion_maxcount < 1.0f)
		{
			self.set (&qfields::ad_minion_maxcount, 3.0f);
		}
		// self.ad_exactskin = ad_WRAITH_SKINPURPLE;   // Purple/Blood skin
		self.set (&qfields::ad_exactskin, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_poisonous = ad_FALSE;      // Must be off for scorpion wraith
		self.set (&qfields::ad_poisonous, 0.0f);
		// self.ad_part_style = ad_PARTICLE_BURST_PURPLE; // Purple cloud
		self.set (&qfields::ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// else if (self.spawnflags & ad_MON_WRAITH_SPIDERS) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_exactskin = ad_WRAITH_SKINGREEN;   // Poison/Green skin
		self.set (&qfields::ad_exactskin, G->VR_ATT_DAGGER_);
		// self.ad_poisonous = ad_TRUE;      // Fires Poison needles
		self.set (&qfields::ad_poisonous, G->TRUE_);
		// self.ad_part_style = ad_PARTICLE_BURST_GREEN;  // Poison cloud
		self.set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
		// else {
		// self.ad_exactskin = ad_WRAITH_SKINBLUE; // Blue/Red skin
	}
	else
	{
		self.set (&qfields::ad_exactskin, 0.0f);
		// self.ad_poisonous = ad_FALSE;    // Must be off for fire wraith
		self.set (&qfields::ad_poisonous, 0.0f);
		// self.ad_part_style = ad_PARTICLE_BURST_FIRE;
		self.set (&qfields::ad_part_style, G->FL_MONSTER_);
		// self.ad_classtype = ad_CT_MONWRAITH;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_MONWRAITH);
	// self.ad_classgroup = ad_CG_SPIDER;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_wraith_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand1 ();
	QCPP_DONEG();
}
void ad_wraith_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand2 ();
	QCPP_DONEG();
}
void ad_wraith_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand3 ();
	QCPP_DONEG();
}
void ad_wraith_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand4 ();
	QCPP_DONEG();
}
void ad_wraith_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand5 ();
	QCPP_DONEG();
}
void ad_wraith_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand6 ();
	QCPP_DONEG();
}
void ad_wraith_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand7 ();
	QCPP_DONEG();
}
void ad_wraith_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand8 ();
	QCPP_DONEG();
}
void ad_wraith_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand9 ();
	QCPP_DONEG();
}
void ad_wraith_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand10 ();
	QCPP_DONEG();
}
void ad_wraith_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand11 ();
	QCPP_DONEG();
}
void ad_wraith_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_stand12 ();
	QCPP_DONEG();
}
void ad_wraith_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk1 ();
	QCPP_DONEG();
}
void ad_wraith_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk2 ();
	QCPP_DONEG();
}
void ad_wraith_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk3 ();
	QCPP_DONEG();
}
void ad_wraith_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk4 ();
	QCPP_DONEG();
}
void ad_wraith_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk5 ();
	QCPP_DONEG();
}
void ad_wraith_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk6 ();
	QCPP_DONEG();
}
void ad_wraith_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk7 ();
	QCPP_DONEG();
}
void ad_wraith_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk8 ();
	QCPP_DONEG();
}
void ad_wraith_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk9 ();
	QCPP_DONEG();
}
void ad_wraith_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_walk10 ();
	QCPP_DONEG();
}
void ad_wraith_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run1 ();
	QCPP_DONEG();
}
void ad_wraith_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run2 ();
	QCPP_DONEG();
}
void ad_wraith_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run3 ();
	QCPP_DONEG();
}
void ad_wraith_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run4 ();
	QCPP_DONEG();
}
void ad_wraith_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run5 ();
	QCPP_DONEG();
}
void ad_wraith_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run6 ();
	QCPP_DONEG();
}
void ad_wraith_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run7 ();
	QCPP_DONEG();
}
void ad_wraith_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run8 ();
	QCPP_DONEG();
}
void ad_wraith_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run9 ();
	QCPP_DONEG();
}
void ad_wraith_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_run10 ();
	QCPP_DONEG();
}
void ad_wraith_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_create_attachment ();
	QCPP_DONEG();
}
void ad_wraith_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_finish_attachment ();
	QCPP_DONEG();
}
void ad_wraith_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_remove_attachment ();
	QCPP_DONEG();
}
void ad_debuff_fade ()
{
	float *const qg = qcvm->globals;
	qc::ad_debuff_fade ();
	QCPP_DONEG();
}
void ad_wraith_debuff_chunk ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_debuff_chunk ();
	QCPP_DONEG();
}
void ad_wraith_debuff_shrink ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_debuff_shrink ();
	QCPP_DONEG();
}
void ad_wraith_fire_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_fire_touch ();
	QCPP_DONEG();
}
void ad_wraith_fire_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_fire_think ();
	QCPP_DONEG();
}
void ad_wraith_debuff_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_debuff_explode (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_wraith_debuff_trail ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_debuff_trail ();
	QCPP_DONEG();
}
void ad_wraith_debuffball ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_debuffball (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_wraith_debuff ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_debuff (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_wraith_debuff1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_debuff1 ();
	QCPP_DONEG();
}
void ad_wraith_magicA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA2 ();
	QCPP_DONEG();
}
void ad_wraith_magicA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA3 ();
	QCPP_DONEG();
}
void ad_wraith_magicA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA4 ();
	QCPP_DONEG();
}
void ad_wraith_magicA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA5 ();
	QCPP_DONEG();
}
void ad_wraith_magicA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA6 ();
	QCPP_DONEG();
}
void ad_wraith_magicA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA7 ();
	QCPP_DONEG();
}
void ad_wraith_magicA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA8 ();
	QCPP_DONEG();
}
void ad_wraith_magicA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA9 ();
	QCPP_DONEG();
}
void ad_wraith_magicA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA10 ();
	QCPP_DONEG();
}
void ad_wraith_magicA11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA11 ();
	QCPP_DONEG();
}
void ad_wraith_magicA12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA12 ();
	QCPP_DONEG();
}
void ad_wraith_magicA13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA13 ();
	QCPP_DONEG();
}
void ad_wraith_magicA14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicA14 ();
	QCPP_DONEG();
}
void ad_wraith_nailball ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_nailball (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_wraith_firenails ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_firenails (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_wraith_nails1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_nails1 ();
	QCPP_DONEG();
}
void ad_wraith_magicC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC2 ();
	QCPP_DONEG();
}
void ad_wraith_magicC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC3 ();
	QCPP_DONEG();
}
void ad_wraith_magicC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC4 ();
	QCPP_DONEG();
}
void ad_wraith_magicC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC5 ();
	QCPP_DONEG();
}
void ad_wraith_magicC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC6 ();
	QCPP_DONEG();
}
void ad_wraith_magicC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC7 ();
	QCPP_DONEG();
}
void ad_wraith_magicC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC8 ();
	QCPP_DONEG();
}
void ad_wraith_magicC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC9 ();
	QCPP_DONEG();
}
void ad_wraith_magicC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC10 ();
	QCPP_DONEG();
}
void ad_wraith_magicC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC11 ();
	QCPP_DONEG();
}
void ad_wraith_magicC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC12 ();
	QCPP_DONEG();
}
void ad_wraith_magicC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC13 ();
	QCPP_DONEG();
}
void ad_wraith_magicC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC14 ();
	QCPP_DONEG();
}
void ad_wraith_magicC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicC15 ();
	QCPP_DONEG();
}
void ad_Setup_WraithEgg ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_WraithEgg (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_wraith_minion1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_minion1 ();
	QCPP_DONEG();
}
void ad_wraith_magicB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB2 ();
	QCPP_DONEG();
}
void ad_wraith_magicB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB3 ();
	QCPP_DONEG();
}
void ad_wraith_magicB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB4 ();
	QCPP_DONEG();
}
void ad_wraith_magicB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB5 ();
	QCPP_DONEG();
}
void ad_wraith_magicB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB6 ();
	QCPP_DONEG();
}
void ad_wraith_magicB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB7 ();
	QCPP_DONEG();
}
void ad_wraith_magicB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB8 ();
	QCPP_DONEG();
}
void ad_wraith_magicB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB9 ();
	QCPP_DONEG();
}
void ad_wraith_magicB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB10 ();
	QCPP_DONEG();
}
void ad_wraith_magicB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB11 ();
	QCPP_DONEG();
}
void ad_wraith_magicB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB12 ();
	QCPP_DONEG();
}
void ad_wraith_magicB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magicB13 ();
	QCPP_DONEG();
}
void ad_wraith_magic ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_magic ();
	QCPP_DONEG();
}
void ad_wraith_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painA1 ();
	QCPP_DONEG();
}
void ad_wraith_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painA2 ();
	QCPP_DONEG();
}
void ad_wraith_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painA3 ();
	QCPP_DONEG();
}
void ad_wraith_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painA4 ();
	QCPP_DONEG();
}
void ad_wraith_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painA5 ();
	QCPP_DONEG();
}
void ad_wraith_painA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painA6 ();
	QCPP_DONEG();
}
void ad_wraith_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB1 ();
	QCPP_DONEG();
}
void ad_wraith_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB2 ();
	QCPP_DONEG();
}
void ad_wraith_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB3 ();
	QCPP_DONEG();
}
void ad_wraith_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB4 ();
	QCPP_DONEG();
}
void ad_wraith_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB5 ();
	QCPP_DONEG();
}
void ad_wraith_painB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB6 ();
	QCPP_DONEG();
}
void ad_wraith_painB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB7 ();
	QCPP_DONEG();
}
void ad_wraith_painB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB8 ();
	QCPP_DONEG();
}
void ad_wraith_painB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB9 ();
	QCPP_DONEG();
}
void ad_wraith_painB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB10 ();
	QCPP_DONEG();
}
void ad_wraith_painB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_painB11 ();
	QCPP_DONEG();
}
void ad_wraith_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_wraith_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_death2 ();
	QCPP_DONEG();
}
void ad_wraith_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_death3 ();
	QCPP_DONEG();
}
void ad_wraith_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_death4 ();
	QCPP_DONEG();
}
void ad_wraith_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_death5 ();
	QCPP_DONEG();
}
void ad_wraith_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_death7 ();
	QCPP_DONEG();
}
void ad_wraith_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_death9 ();
	QCPP_DONEG();
}
void ad_wraith_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_death11 ();
	QCPP_DONEG();
}
void ad_wraith_death13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_death13 ();
	QCPP_DONEG();
}
void ad_wraith_death15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_death15 ();
	QCPP_DONEG();
}
void ad_wraith_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_wraith_die ();
	QCPP_DONEG();
}
void ad_monster_wraith ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_wraith ();
	QCPP_DONEG();
}
} // namespace qct
