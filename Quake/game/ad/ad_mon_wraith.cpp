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
#include "vr_to.h"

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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cannot_find_scorpion_template_nl {69680}; // "........ Cannot find scorpion template!\n"
constexpr game::StrImm cannot_find_spider_template_nl {69679}; // "........ Cannot find spider template!\n"
constexpr game::StrImm drole_r_explode_wav {67647}; // "drole/r_explode.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_wraithminion {57130}; // "monster_wraithminion"
constexpr game::StrImm monster_wraithminion2 {57131}; // "monster_wraithminion2"
constexpr game::StrImm progs_gib_wraith1_mdl {69684}; // "progs/gib_wraith1.mdl"
constexpr game::StrImm progs_gib_wraith2_mdl {69685}; // "progs/gib_wraith2.mdl"
constexpr game::StrImm progs_gib_wraith3_mdl {69686}; // "progs/gib_wraith3.mdl"
constexpr game::StrImm progs_mon_wraith_glow_mdl {69683}; // "progs/mon_wraith_glow.mdl"
constexpr game::StrImm progs_mon_wraith_mdl {69682}; // "progs/mon_wraith.mdl"
constexpr game::StrImm was_shattered_by_a_wraith_nl {69692}; // " was shattered by a Wraith\n"
constexpr game::StrImm wraith_attack1_wav {69619}; // "wraith/attack1.wav"
constexpr game::StrImm wraith_attack2_wav {69647}; // "wraith/attack2.wav"
constexpr game::StrImm wraith_attack3_wav {69672}; // "wraith/attack3.wav"
constexpr game::StrImm wraith_bounce_wav {67663}; // "wraith/bounce.wav"
constexpr game::StrImm wraith_death1_wav {69681}; // "wraith/death1.wav"
constexpr game::StrImm wraith_idle1_wav {69687}; // "wraith/idle1.wav"
constexpr game::StrImm wraith_idle2_wav {69688}; // "wraith/idle2.wav"
constexpr game::StrImm wraith_idle3_wav {69689}; // "wraith/idle3.wav"
constexpr game::StrImm wraith_pain1_wav {69690}; // "wraith/pain1.wav"
constexpr game::StrImm wraith_sight1_wav {69691}; // "wraith/sight1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_wraith.qc:54
void ad_wraith_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand1);
	// void() ad_wraith_stand1 =[ $stand4, ad_wraith_stand2 ] { ad_monster_idle_sound();ad_ai_stand();};
	game::self ().state (4.0f, G->ad_wraith_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:55
void ad_wraith_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand2);
	// void() ad_wraith_stand2 =[ $stand5, ad_wraith_stand3 ] { ad_ai_stand();};
	game::self ().state (5.0f, G->ad_wraith_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:56
void ad_wraith_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand3);
	// void() ad_wraith_stand3 =[ $stand6, ad_wraith_stand4 ] { ad_ai_stand();};
	game::self ().state (6.0f, G->ad_wraith_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:57
void ad_wraith_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand4);
	// void() ad_wraith_stand4 =[ $stand7, ad_wraith_stand5 ] { ad_ai_stand();};
	game::self ().state (7.0f, G->ad_wraith_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:58
void ad_wraith_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand5);
	// void() ad_wraith_stand5 =[ $stand8, ad_wraith_stand6 ] { ad_ai_stand();};
	game::self ().state (8.0f, G->ad_wraith_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:59
void ad_wraith_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand6);
	// void() ad_wraith_stand6 =[ $stand9, ad_wraith_stand7 ] { ad_ai_stand();};
	game::self ().state (9.0f, G->ad_wraith_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:60
void ad_wraith_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand7);
	// void() ad_wraith_stand7 =[ $stand9, ad_wraith_stand8 ] { ad_ai_stand();};
	game::self ().state (9.0f, G->ad_wraith_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:61
void ad_wraith_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand8);
	// void() ad_wraith_stand8 =[ $stand8, ad_wraith_stand9 ] { ad_ai_stand();};
	game::self ().state (8.0f, G->ad_wraith_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:62
void ad_wraith_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand9);
	// void() ad_wraith_stand9 =[ $stand7, ad_wraith_stand10 ] { ad_ai_stand();};
	game::self ().state (7.0f, G->ad_wraith_stand10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:63
void ad_wraith_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand10);
	// void() ad_wraith_stand10 =[ $stand6, ad_wraith_stand11 ] { ad_ai_stand();};
	game::self ().state (6.0f, G->ad_wraith_stand11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:64
void ad_wraith_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand11);
	// void() ad_wraith_stand11 =[ $stand5, ad_wraith_stand12 ] { ad_ai_stand();};
	game::self ().state (5.0f, G->ad_wraith_stand12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:65
void ad_wraith_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_stand12);
	// void() ad_wraith_stand12 =[ $stand4, ad_wraith_stand1 ] { ad_ai_stand();};
	game::self ().state (4.0f, G->ad_wraith_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_wraith.qc:68
void ad_wraith_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk1);
	// void() ad_wraith_walk1 =[ $stand3, ad_wraith_walk2 ] { ad_monster_idle_sound();ad_ai_walk(8);};
	game::self ().state (3.0f, G->ad_wraith_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_wraith.qc:69
void ad_wraith_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk2);
	// void() ad_wraith_walk2 =[ $stand4, ad_wraith_walk3 ] { ad_ai_walk(7);};
	game::self ().state (4.0f, G->ad_wraith_walk3);
	qc::ad_ai_walk (7.0f);
}

// ad/ad_mon_wraith.qc:70
void ad_wraith_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk3);
	// void() ad_wraith_walk3 =[ $stand5, ad_wraith_walk4 ] { ad_ai_walk(7);};
	game::self ().state (5.0f, G->ad_wraith_walk4);
	qc::ad_ai_walk (7.0f);
}

// ad/ad_mon_wraith.qc:71
void ad_wraith_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk4);
	// void() ad_wraith_walk4 =[ $stand6, ad_wraith_walk5 ] { ad_ai_walk(6);};
	game::self ().state (6.0f, G->ad_wraith_walk5);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_wraith.qc:72
void ad_wraith_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk5);
	// void() ad_wraith_walk5 =[ $stand7, ad_wraith_walk6 ] { ad_ai_walk(6);};
	game::self ().state (7.0f, G->ad_wraith_walk6);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_wraith.qc:73
void ad_wraith_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk6);
	// void() ad_wraith_walk6 =[ $stand8, ad_wraith_walk7 ] { ad_ai_walk(5);};
	game::self ().state (8.0f, G->ad_wraith_walk7);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_wraith.qc:74
void ad_wraith_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk7);
	// void() ad_wraith_walk7 =[ $stand9, ad_wraith_walk8 ] { ad_ai_walk(5);};
	game::self ().state (9.0f, G->ad_wraith_walk8);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_wraith.qc:75
void ad_wraith_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk8);
	// void() ad_wraith_walk8 =[ $stand10, ad_wraith_walk9 ] { ad_ai_walk(4);};
	game::self ().state (10.0f, G->ad_wraith_walk9);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_wraith.qc:76
void ad_wraith_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk9);
	// void() ad_wraith_walk9 =[ $stand11, ad_wraith_walk10 ] { ad_ai_walk(8);};
	game::self ().state (11.0f, G->ad_wraith_walk10);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_wraith.qc:77
void ad_wraith_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_walk10);
	// void() ad_wraith_walk10 =[ $stand12, ad_wraith_walk1 ] { ad_ai_walk(8);};
	game::self ().state (12.0f, G->ad_wraith_walk1);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_wraith.qc:80
void ad_wraith_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run1);
	float t0, t1, t2;
	// void() ad_wraith_run1 =[ $stand3, ad_wraith_run2 ] {ad_monster_idle_sound();
	game::self ().state (3.0f, G->ad_wraith_run2);
	qc::ad_monster_idle_sound (game::self ());
	// if (self.ad_meleeattack < time) {
	if (E (G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() + random() + random() * 4);
		t0 = G->time + 4.0f;
		t1 = qbi::random ();
		t1 = t1 + qbi::random ();
		t2 = qbi::random () * 4.0f;
		t0 = t0 + (t1 + t2);
		game::self ().set (&qfields::ad_meleeattack, t0);
		// self.lefty = rint(1 - self.lefty);
		game::self ().set (&qfields::lefty, qbi::rint (1.0f - E (G->self)->lefty));
	}
	// ad_ai_run(8);
	qc::ad_ai_run (8.0f);
	// };
}

// ad/ad_mon_wraith.qc:87
void ad_wraith_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run2);
	// void() ad_wraith_run2 =[ $stand4, ad_wraith_run3 ] {ad_ai_run(7);};
	game::self ().state (4.0f, G->ad_wraith_run3);
	qc::ad_ai_run (7.0f);
}

// ad/ad_mon_wraith.qc:88
void ad_wraith_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run3);
	// void() ad_wraith_run3 =[ $stand5, ad_wraith_run3 ] {ad_ai_run(7);};
	game::self ().state (5.0f, G->ad_wraith_run3);
	qc::ad_ai_run (7.0f);
}

// ad/ad_mon_wraith.qc:89
void ad_wraith_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run4);
	// void() ad_wraith_run4 =[ $stand6, ad_wraith_run3 ] {ad_ai_run(6);};
	game::self ().state (6.0f, G->ad_wraith_run3);
	qc::ad_ai_run (6.0f);
}

// ad/ad_mon_wraith.qc:90
void ad_wraith_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run5);
	// void() ad_wraith_run5 =[ $stand7, ad_wraith_run3 ] {ad_ai_run(6);};
	game::self ().state (7.0f, G->ad_wraith_run3);
	qc::ad_ai_run (6.0f);
}

// ad/ad_mon_wraith.qc:91
void ad_wraith_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run6);
	// void() ad_wraith_run6 =[ $stand8, ad_wraith_run3 ] {ad_ai_run(5);};
	game::self ().state (8.0f, G->ad_wraith_run3);
	qc::ad_ai_run (5.0f);
}

// ad/ad_mon_wraith.qc:92
void ad_wraith_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run7);
	// void() ad_wraith_run7 =[ $stand9, ad_wraith_run3 ] {ad_ai_run(5);};
	game::self ().state (9.0f, G->ad_wraith_run3);
	qc::ad_ai_run (5.0f);
}

// ad/ad_mon_wraith.qc:93
void ad_wraith_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run8);
	// void() ad_wraith_run8 =[ $stand10, ad_wraith_run3 ] {ad_ai_run(4);};
	game::self ().state (10.0f, G->ad_wraith_run3);
	qc::ad_ai_run (4.0f);
}

// ad/ad_mon_wraith.qc:94
void ad_wraith_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run9);
	// void() ad_wraith_run9 =[ $stand11, ad_wraith_run3 ] {ad_ai_run(8);};
	game::self ().state (11.0f, G->ad_wraith_run3);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_wraith.qc:95
void ad_wraith_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_run10);
	// void() ad_wraith_run10 =[ $stand12, ad_wraith_run3 ] {ad_ai_run(8);};
	game::self ().state (12.0f, G->ad_wraith_run3);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_wraith.qc:101
void ad_wraith_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = ad_MODEL_PROJ_WBALL;
		self->ad_attachment.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WBALL));
		// self.ad_attachment.alpha = 0.85;
		self->ad_attachment.set (&qfields::alpha, 0.850000024f);
	}
	// if (!self.ad_attachment2) {
	if (!self->ad_attachment2)
	{
		// self.ad_attachment2 = spawn();
		self.set (&qfields::ad_attachment2, bi::spawn ());
		// self.ad_attachment2.owner = self;
		self->ad_attachment2.set (&qfields::owner, self);
		// self.ad_attachment2.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment2.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment2.mdl = ad_MODEL_PROJ_WBALL;
		self->ad_attachment2.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WBALL));
		// self.ad_attachment2.alpha = 0.85;
		self->ad_attachment2.set (&qfields::alpha, 0.850000024f);
	}
	// if (!self.ad_attachment3) {
	if (!self->ad_attachment3)
	{
		// self.ad_attachment3 = spawn();
		self.set (&qfields::ad_attachment3, bi::spawn ());
		// self.ad_attachment3.owner = self;
		self->ad_attachment3.set (&qfields::owner, self);
		// self.ad_attachment3.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment3.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment3.mdl = self.ad_weaponglow;
		self->ad_attachment3.set (&qfields::mdl, self->ad_weaponglow);
		// self.ad_attachment3.alpha = 0.5;
		self->ad_attachment3.set (&qfields::alpha, 0.5f);
	}
	// };
}

// ad/ad_mon_wraith.qc:128
void ad_wraith_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_finish_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.state = ad_STATE_OFF;
		self->ad_attachment.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// setmodel(self.ad_attachment2, "");
		bi::setmodel (self->ad_attachment2, qstr::empty);
		// self.ad_attachment2.state = ad_STATE_OFF;
		self->ad_attachment2.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.ad_attachment3) {
	if (self->ad_attachment3)
	{
		// setmodel(self.ad_attachment3, "");
		bi::setmodel (self->ad_attachment3, qstr::empty);
		// self.ad_attachment3.state = ad_STATE_OFF;
		self->ad_attachment3.set (&qfields::state, G->VR_ATT_DAGGER_);
		// self.ad_attachment3.velocity = '0 0 0';
		self->ad_attachment3.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// ad/ad_mon_wraith.qc:146
void ad_wraith_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// self.ad_attachment2.think = ad_SUB_Remove;
		self->ad_attachment2.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment2.nextthink = time + 0.1;
		self->ad_attachment2.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (self.ad_attachment3) {
	if (self->ad_attachment3)
	{
		// self.ad_attachment3.think = ad_SUB_Remove;
		self->ad_attachment3.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment3.nextthink = time + 0.1;
		self->ad_attachment3.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_wraith.qc:166
void ad_debuff_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_debuff_fade);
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
		self.set (&qfields::model, qstr::empty);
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
void ad_wraith_debuff_chunk (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_chunk);
	// self.think = ad_debuff_fade;
	self.set (&qfields::think, G->ad_debuff_fade);
	// self.nextthink = time + ad_FADEDEBUFF_TIME;
	self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// self.ltime = self.nextthink;
	self.set (&qfields::ltime, self->nextthink);
	// };
}

// ad/ad_mon_wraith.qc:194
void ad_wraith_debuff_shrink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_shrink);
	// self.lip = self.frame - 1;
	self.set (&qfields::lip, self->frame - 1.0f);
	// if (self.lip < 0) ad_wraith_debuff_chunk();
	if (self->lip < 0.0f)
	{
		qc::ad_wraith_debuff_chunk (self);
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
void ad_wraith_fire_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_fire_touch);
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// if (other.ad_classtype == ad_CT_TEMPSTREAM) return;
	if (E (G->other)->ad_classtype == G->ad_CT_TEMPSTREAM)
	{
		return;
	}
	// if (other.health > 0) return;
	if (E (G->other)->health > 0.0f)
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
	self.set (&qfields::model, qstr::empty);
	// self.think = ad_SUB_Remove;
	self.set (&qfields::think, G->ad_SUB_Remove);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_wraith.qc:230
void ad_wraith_fire_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_fire_think);
	float t0, t1;
	// self.velocity_z = self.velocity_z + 10 + (random() * 20);
	t0 = self->velocity.z + 10.0f;
	t1 = qbi::random () * 20.0f;
	t0 = t0 + t1;
	QSETF (self, fld::velocity_z, 588346, t0);
	// self.velocity = self.velocity - (self.velocity * 0.125);
	self.set (&qfields::velocity, self->velocity - (self->velocity * 0.125f));
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (self.frame > self.count) ad_SUB_Remove();
	if (self->frame > self->count)
	{
		qc::ad_SUB_Remove (self);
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
	const FnFrame frame (fnum::ad_wraith_debuff_explode);
	float ad_fire_loop, t2;
	glm::vec3 ad_fire_angles, ad_org, ad_dir;
	// ad_fire_loop = 0;
	ad_fire_loop = 0.0f;
	// ad_fire_angles = '0 0 0';
	ad_fire_angles = glm::vec3 (0.0f, 0.0f, 0.0f);
	// while (ad_fire_loop < 360) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_fire_loop < 360.0f))
			break;
		// ad_newmis = spawn();
		G->ad_newmis = Ent (bi::spawn ().ofs ());
		// ad_newmis.ad_classtype = ad_CT_TEMPSTREAM;
		G->ad_newmis.set (&qfields::ad_classtype, G->ad_CT_TEMPSTREAM);
		// ad_newmis.movetype = ad_MOVETYPE_FLY;  // Fly, no gravity
		G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// ad_newmis.solid = ad_SOLID_TRIGGER;
		G->ad_newmis.set (&qfields::solid, G->TRUE_);
		// setmodel(ad_newmis, ad_SBURST_FLAME);
		bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_FLAME));
		// ad_org = ad_start_org;
		ad_org = ad_start_org;
		// ad_org_z = ad_org_z + (ad_crandom() * 24);
		t2 = qc::ad_crandom () * 24.0f;
		ad_org.z = ad_org.z + t2;
		// setorigin(ad_newmis, ad_org);
		bi::setorigin (G->ad_newmis, ad_org);
		// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_fire_angles_y = ad_fire_loop;
		ad_fire_angles.y = ad_fire_loop;
		// makevectors(ad_fire_angles);
		bi::makevectors (ad_fire_angles);
		// ad_dir = ad_vecrand(0,50,ad_FALSE);
		ad_dir = qc::ad_vecrand (0.0f, 50.0f, G->cVR_OffHand);
		// ad_dir = ad_dir + (v_forward * (400 + random() * 50));
		t2 = qbi::random () * 50.0f;
		ad_dir = ad_dir + (G->v_forward * (400.0f + t2));
		// ad_newmis.velocity = ad_dir;
		G->ad_newmis.set (&qfields::velocity, ad_dir);
		// ad_newmis.count = 6;
		G->ad_newmis.set (&qfields::count, 6.0f);
		// ad_newmis.frame = rint(random()*2);
		F (OFS_RETURN) = qbi::rint (qbi::random () * 2.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		// if (ad_engine == ad_ENG_DPEXT) ad_newmis.effects = ad_newmis.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			G->ad_newmis.set (&qfields::effects, E (G->ad_newmis)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// ad_newmis.think = ad_wraith_fire_think;
		G->ad_newmis.set (&qfields::think, G->ad_wraith_fire_think);
		// ad_newmis.touch = ad_wraith_fire_touch;
		G->ad_newmis.set (&qfields::touch, G->ad_wraith_fire_touch);
		// ad_newmis.nextthink = time + 0.1;
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
		// ad_fire_loop = ad_fire_loop + rint(random()*15);
		ad_fire_loop = ad_fire_loop + qbi::rint (qbi::random () * 15.0f);
	}
	// }
	// };
}

// ad/ad_mon_wraith.qc:282
void ad_wraith_debuff_trail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_trail);
	float ad_tdist, ad_tloop, ad_tcount, ad_tpc, t0;
	int ad_tent;
	glm::vec3 ad_org, ad_orgofs, ad_dir, ad_tvec, ad_tang, v0;
	// makevectors (self.angles);
	bi::makevectors (E (G->self)->angles);
	// ad_orgofs = '52 4 6';
	ad_orgofs = glm::vec3 (52.0f, 4.0f, 6.0f);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = E (G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	// ad_tvec = ad_SUB_orgEnemyTarget() - ad_org;
	ad_tvec = qc::ad_SUB_orgEnemyTarget (game::self ()) - ad_org;
	// ad_dir = normalize(ad_tvec);
	ad_dir = qbi::normalize (ad_tvec);
	// ad_tang = vectoangles(ad_dir);
	ad_tang = bi::vectoangles (ad_dir);
	// ad_tpc = pointcontents(ad_org);
	ad_tpc = bi::pointcontents (ad_org);
	// if (ad_tpc == ad_CONTENT_SOLID || ad_tpc == ad_CONTENT_SKY) return;
	if ((ad_tpc == G->CONTENT_SOLID_) || (ad_tpc == G->CONTENT_SKY_))
	{
		return;
	}
	// ad_tpc = pointcontents(ad_org+(ad_dir*16));
	ad_tpc = bi::pointcontents (ad_org + (ad_dir * 16.0f));
	// if (ad_tpc == ad_CONTENT_SOLID || ad_tpc == ad_CONTENT_SKY) return;
	if ((ad_tpc == G->CONTENT_SOLID_) || (ad_tpc == G->CONTENT_SKY_))
	{
		return;
	}
	// traceline(ad_org, ad_SUB_orgEnemyTarget(), ad_FALSE, self);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (game::self ()));
	bi::traceline (ad_org, QV (OFS_RETURN), G->cVR_OffHand, G->self);
	// ad_tdist = trace_fraction * vlen(ad_tvec);
	ad_tdist = G->trace_fraction * qbi::vlen (ad_tvec);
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
	if ((float)((int)E (G->trace_ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.owner = self; // Fix for T_damage inside ApplyFireDmg
		game::self ().set (&qfields::owner, G->self);
		// ad_ApplyFireDmg(ad_SUB_entEnemyTarget(), ad_DAMAGE_PYROWRAITH, ad_DAMAGE_PYROWRAITH);
		F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (game::self ()).bits ();
		F (OFS_PARM1) = G->VR_MELEE_JUMP_;
		F (OFS_PARM2) = G->VR_MELEE_JUMP_;
		QCPP_CALL (588491, 3, qct::ad_ApplyFireDmg);
		// else if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE))
	}
	else
	{
		t0 = qc::ad_ai_foundbreakable (G->self, G->trace_ent, G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			// ad_T_Damage (trace_ent, self, self, 100, ad_DAMARMOR);
			qc::ad_T_Damage (G->trace_ent, G->self, G->self, 100.0f, G->TRUE_);
		}
		// while(ad_tcount < ad_tloop) {
	}
	for (;;)
	{
		frame.loop ();
		if (!(ad_tcount < ad_tloop))
			break;
		// ad_tvec = ad_org + (ad_dir* (16 + ad_tcount*32) );
		ad_tvec = ad_org + (ad_dir * (16.0f + (ad_tcount * 32.0f)));
		// ad_tent = spawn();
		ad_tent = bi::spawn ().ofs ();
		// ad_tent.owner = self;
		Ent (ad_tent).set (&qfields::owner, G->self);
		// ad_tent.ad_classtype = ad_CT_PROJ_WBOLT;
		Ent (ad_tent).set (&qfields::ad_classtype, G->ad_CT_PROJ_WBOLT);
		// setsize (ad_tent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (Ent (ad_tent), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_tent.movetype = ad_MOVETYPE_FLYMISSILE; // Needs to float up
		Ent (ad_tent).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// ad_tent.solid = ad_SOLID_NOT;
		Ent (ad_tent).set (&qfields::solid, 0.0f);
		// setmodel(ad_tent, ad_MODEL_PROJ_WTRAIL);
		bi::setmodel (Ent (ad_tent), Str (G->ad_MODEL_PROJ_WTRAIL));
		// setorigin(ad_tent, ad_tvec);
		bi::setorigin (Ent (ad_tent), ad_tvec);
		// ad_tent.velocity = -v_up*5; // Slowly drift up to create trail particles
		Ent (ad_tent).set (&qfields::velocity, (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 5.0f);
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
	ad_tent = bi::spawn ().ofs ();
	// ad_tent.owner = self;
	Ent (ad_tent).set (&qfields::owner, G->self);
	// ad_tent.ad_classtype = ad_CT_PROJ_WBOLT;
	Ent (ad_tent).set (&qfields::ad_classtype, G->ad_CT_PROJ_WBOLT);
	// setsize (ad_tent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (Ent (ad_tent), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_tent.movetype = ad_MOVETYPE_FLYMISSILE;// Needs to float upward
	Ent (ad_tent).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// ad_tent.solid = ad_SOLID_NOT;
	Ent (ad_tent).set (&qfields::solid, 0.0f);
	// setmodel(ad_tent, ad_MODEL_PROJ_WBALL); // Initial ball
	bi::setmodel (Ent (ad_tent), Str (G->ad_MODEL_PROJ_WBALL));
	// setorigin(ad_tent, self.ad_finaldest); // Move ball to end of final segment
	bi::setorigin (Ent (ad_tent), E (G->self)->ad_finaldest);
	// ad_tent.velocity = -v_up*5;   // Slowly drift upwards
	Ent (ad_tent).set (&qfields::velocity, (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 5.0f);
	// ad_tent.avelocity = '100 100 100';  // Slight rotation on all axis
	Ent (ad_tent).set (&qfields::avelocity, glm::vec3 (100.0f, 100.0f, 100.0f));
	// ad_tent.frame = 6;      // Start really large
	Ent (ad_tent).set (&qfields::frame, 6.0f);
	// ad_tent.skin = ad_BALL_DEBUFF_COL2;
	Ent (ad_tent).set (&qfields::skin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_tent.think = ad_wraith_debuff_shrink; // Animate manually
	Ent (ad_tent).set (&qfields::think, G->ad_wraith_debuff_shrink);
	// ad_tent.nextthink = time + 0.1;
	Ent (ad_tent).set (&qfields::nextthink, G->time + 0.100000001f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION); // hard coded explosion
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_finaldest_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->ad_finaldest.x);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_finaldest_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->ad_finaldest.y);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_finaldest_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->ad_finaldest.z);
	// sound(ad_tent, ad_CHAN_WEAPON, "drole/r_explode.wav", 1, ad_ATTN_NORM);
	qc::sound (Ent (ad_tent), G->TRUE_, qstr::drole_r_explode_wav, 1.0f, G->TRUE_);
	// ad_wraith_debuff_explode(self.ad_finaldest);
	qc::ad_wraith_debuff_explode (E (G->self)->ad_finaldest);
	// };
}

// ad/ad_mon_wraith.qc:388
void ad_wraith_debuffball (Ent self, Ent ad_handent, glm::vec3 ad_orgofs, glm::vec3 ad_orgside, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuffball);
	glm::vec3 ad_org, v0;
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// ad_handent.state = ad_STATE_ON;
		ad_handent.set (&qfields::state, G->TRUE_);
		// setorigin(ad_handent, self.origin);
		bi::setorigin (ad_handent, self->origin);
		// setmodel(ad_handent, ad_handent.mdl);
		bi::setmodel (ad_handent, E (ad_handent)->mdl);
		// setsize (ad_handent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (ad_handent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_handent.movetype = ad_MOVETYPE_NONE;
		ad_handent.set (&qfields::movetype, 0.0f);
		// ad_handent.solid = ad_SOLID_NOT;
		ad_handent.set (&qfields::solid, 0.0f);
		// ad_handent.skin = ad_BALL_DEBUFF_COL1;
		ad_handent.set (&qfields::skin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// ad_org = self.origin + v_forward*ad_orgofs_x + ad_orgside*ad_orgofs_y + v_up*ad_orgofs_z;
	v0 = self->origin + (G->v_forward * ad_orgofs.x);
	v0 = v0 + (ad_orgside * ad_orgofs.y);
	ad_org = v0 + (G->v_up * ad_orgofs.z);
	// setorigin(ad_handent, ad_org);
	bi::setorigin (ad_handent, ad_org);
	// ad_handent.angles_y = rint(random()*359);
	F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
	QSETF (ad_handent, fld::angles_y, 588645, F (OFS_RETURN));
	// ad_handent.frame = ad_dbframe;
	ad_handent.set (&qfields::frame, ad_dbframe);
	// };
}

// ad/ad_mon_wraith.qc:411
void ad_wraith_debuff (Ent self, glm::vec3 ad_orgofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff);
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
		qc::sound (self, G->TRUE_, qstr::wraith_attack1_wav, 1.0f, G->TRUE_);
		// setorigin(self.ad_attachment3, self.origin);
		bi::setorigin (self->ad_attachment3, self->origin);
		// setmodel(self.ad_attachment3, self.ad_attachment3.mdl);
		bi::setmodel (self->ad_attachment3, E (self->ad_attachment3)->mdl);
		// setsize (self.ad_attachment3, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment3, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment3.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment3.set (&qfields::movetype, 0.0f);
		// self.ad_attachment3.solid = ad_SOLID_NOT;
		self->ad_attachment3.set (&qfields::solid, 0.0f);
	}
	// self.skin = self.ad_exactskin + 1;
	self.set (&qfields::skin, self->ad_exactskin + 1.0f);
	// self.alpha = ad_WRAITH_ALPHAFIRE;
	self.set (&qfields::alpha, G->TRUE_);
	// ad_particle_explode(self.origin, 20, 2, self.ad_part_style, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode (self, self->origin, 20.0f, 2.0f, self->ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// self.ad_attachment3.angles = self.angles;
	self->ad_attachment3.set (&qfields::angles, self->angles);
	// self.ad_attachment3.frame = self.frame;
	self->ad_attachment3.set (&qfields::frame, self->frame);
	// self.ad_attachment3.velocity = self.velocity;
	self->ad_attachment3.set (&qfields::velocity, self->velocity);
	// self.ad_attachment3.alpha = 0.1 + random()*0.5;
	t0 = self->ad_attachment3.bits ();
	t1 = QI (qbi::random () * 0.5f);
	Ent (QI (t0)).set (&qfields::alpha, 0.100000001f + QF (t1));
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_wraith_debuffball(self.ad_attachment, ad_orgofs, v_right, ad_dbframe);
	qc::ad_wraith_debuffball (self, self->ad_attachment, ad_orgofs, G->v_right, ad_dbframe);
	// ad_wraith_debuffball(self.ad_attachment2, ad_orgofs, -v_right, ad_dbframe);
	qc::ad_wraith_debuffball (self, self->ad_attachment2, ad_orgofs, glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right, ad_dbframe);
	// };
}

// ad/ad_mon_wraith.qc:454
void ad_wraith_debuff1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff1);
	// void() ad_wraith_debuff1 =[ $magicA1, ad_wraith_magicA2 ] {ad_ai_face();};
	self.state (13.0f, G->ad_wraith_magicA2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_wraith.qc:455
void ad_wraith_magicA2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA2);
	// void() ad_wraith_magicA2 =[ $magicA2, ad_wraith_magicA3 ] {ad_ai_face();};
	self.state (14.0f, G->ad_wraith_magicA3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_wraith.qc:456
void ad_wraith_magicA3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA3);
	// void() ad_wraith_magicA3 =[ $magicA3, ad_wraith_magicA4 ] {ad_wraith_debuff('30 32 8',0);};
	self.state (15.0f, G->ad_wraith_magicA4);
	qc::ad_wraith_debuff (self, glm::vec3 (30.0f, 32.0f, 8.0f), 0.0f);
}

// ad/ad_mon_wraith.qc:457
void ad_wraith_magicA4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA4);
	// void() ad_wraith_magicA4 =[ $magicA4, ad_wraith_magicA5 ] {ad_wraith_debuff('14 46 20',1);};
	self.state (16.0f, G->ad_wraith_magicA5);
	qc::ad_wraith_debuff (self, glm::vec3 (14.0f, 46.0f, 20.0f), 1.0f);
}

// ad/ad_mon_wraith.qc:458
void ad_wraith_magicA5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA5);
	// void() ad_wraith_magicA5 =[ $magicA5, ad_wraith_magicA6 ] {ad_wraith_debuff('-6 46 28',2);};
	self.state (17.0f, G->ad_wraith_magicA6);
	qc::ad_wraith_debuff (self, glm::vec3 (-6.0f, 46.0f, 28.0f), 2.0f);
}

// ad/ad_mon_wraith.qc:459
void ad_wraith_magicA6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA6);
	// void() ad_wraith_magicA6 =[ $magicA6, ad_wraith_magicA7 ] {ad_wraith_debuff('-12 40 28',3);};
	self.state (18.0f, G->ad_wraith_magicA7);
	qc::ad_wraith_debuff (self, glm::vec3 (-12.0f, 40.0f, 28.0f), 3.0f);
}

// ad/ad_mon_wraith.qc:460
void ad_wraith_magicA7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA7);
	// void() ad_wraith_magicA7 =[ $magicA7, ad_wraith_magicA8 ] {ad_wraith_debuff('0 46 30',3);};
	self.state (19.0f, G->ad_wraith_magicA8);
	qc::ad_wraith_debuff (self, glm::vec3 (0.0f, 46.0f, 30.0f), 3.0f);
}

// ad/ad_mon_wraith.qc:461
void ad_wraith_magicA8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA8);
	// void() ad_wraith_magicA8 =[ $magicA8, ad_wraith_magicA9 ] {ad_wraith_debuff('16 42 24',4);};
	self.state (20.0f, G->ad_wraith_magicA9);
	qc::ad_wraith_debuff (self, glm::vec3 (16.0f, 42.0f, 24.0f), 4.0f);
}

// ad/ad_mon_wraith.qc:462
void ad_wraith_magicA9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA9);
	// void() ad_wraith_magicA9 =[ $magicA9, ad_wraith_magicA10 ] {ad_wraith_debuff('32 38 20',4);};
	self.state (21.0f, G->ad_wraith_magicA10);
	qc::ad_wraith_debuff (self, glm::vec3 (32.0f, 38.0f, 20.0f), 4.0f);
}

// ad/ad_mon_wraith.qc:463
void ad_wraith_magicA10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA10);
	// void() ad_wraith_magicA10 =[ $magicA10, ad_wraith_magicA11 ] {ad_wraith_debuff('48 26 10',5);};
	self.state (22.0f, G->ad_wraith_magicA11);
	qc::ad_wraith_debuff (self, glm::vec3 (48.0f, 26.0f, 10.0f), 5.0f);
}

// ad/ad_mon_wraith.qc:464
void ad_wraith_magicA11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA11);
	// void() ad_wraith_magicA11 =[ $magicA11, ad_wraith_magicA12 ] {ad_wraith_debuff('52 14 6',5);};
	self.state (23.0f, G->ad_wraith_magicA12);
	qc::ad_wraith_debuff (self, glm::vec3 (52.0f, 14.0f, 6.0f), 5.0f);
}

// ad/ad_mon_wraith.qc:465
void ad_wraith_magicA12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA12);
	// void() ad_wraith_magicA12 =[ $magicA12, ad_wraith_magicA13 ] {
	game::self ().state (24.0f, G->ad_wraith_magicA13);
	// ad_wraith_debuff('52 4 6',6);
	qc::ad_wraith_debuff (game::self (), glm::vec3 (52.0f, 4.0f, 6.0f), 6.0f);
	// ad_wraith_debuff_trail();
	qc::ad_wraith_debuff_trail ();
	// self.skin = self.ad_exactskin;
	game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA;
	game::self ().set (&qfields::alpha, G->VR_SLAP_RADIAL_);
	// };
}

// ad/ad_mon_wraith.qc:471
void ad_wraith_magicA13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA13);
	// void() ad_wraith_magicA13 =[ $magicA13, ad_wraith_magicA14 ] {ad_wraith_finish_attachment();};
	self.state (25.0f, G->ad_wraith_magicA14);
	qc::ad_wraith_finish_attachment (self);
}

// ad/ad_mon_wraith.qc:472
void ad_wraith_magicA14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicA14);
	// void() ad_wraith_magicA14 =[ $magicA14, ad_wraith_run1 ] {};
	game::self ().state (26.0f, G->ad_wraith_run1);
}

// ad/ad_mon_wraith.qc:481
void ad_wraith_nailball (Ent self, glm::vec3 ad_orgofs, float ad_nbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_nailball);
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
		self->ad_attachment.set (&qfields::state, G->TRUE_);
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// if (self.spawnflags & ad_MON_WRAITH_SPIDERS) self.ad_attachment.skin = ad_BALL_NAIL_COL2;
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			self->ad_attachment.set (&qfields::skin, G->TRUE_);
			// else self.ad_attachment.skin = ad_BALL_NAIL_COL1;
		}
		else
		{
			self->ad_attachment.set (&qfields::skin, 0.0f);
			// self.ad_pain_finished = time + 1;
		}
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// sound (self, ad_CHAN_WEAPON, "wraith/attack2.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::wraith_attack2_wav, 1.0f, G->TRUE_);
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	// setorigin(self.ad_attachment, ad_org);
	bi::setorigin (self->ad_attachment, ad_org);
	// self.ad_attachment.angles_y = rint(random()*359);
	t0 = self->ad_attachment.bits ();
	F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
	QSETF (QI (t0), fld::angles_y, 588854, F (OFS_RETURN));
	// self.ad_attachment.frame = ad_nbframe;
	self->ad_attachment.set (&qfields::frame, ad_nbframe);
	// };
}

// ad/ad_mon_wraith.qc:514
void ad_wraith_firenails (Ent self, glm::vec3 ad_boneofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_firenails);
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
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_boneofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_boneofs);
	// ad_dir = ad_SUB_orgEnemyTarget() + v_right*(ad_BONEOFFSET*3);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) + (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_WBONE, t0 + QF (t1));
	// ad_dir = ad_SUB_orgEnemyTarget() - v_right*(ad_BONEOFFSET*3);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) - (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_WBONE, t0 + QF (t1));
	// ad_dir = ad_SUB_orgEnemyTarget() + v_up*ad_BONEOFFSET;
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) + (G->v_up * G->FL_CLIENT_);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_WBONE, t0 + QF (t1));
	// ad_dir = ad_SUB_orgEnemyTarget() - v_up*ad_BONEOFFSET;
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) - (G->v_up * G->FL_CLIENT_);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_WBONE, t0 + QF (t1));
	// };
}

// ad/ad_mon_wraith.qc:542
void ad_wraith_nails1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_nails1);
	// void() ad_wraith_nails1 =[ $magicC1, ad_wraith_magicC2 ] {ad_ai_face();
	self.state (40.0f, G->ad_wraith_magicC2);
	qc::ad_ai_face (self);
	// ad_SUB_AttackFinished(1 + random()); // Fire more frequent
	QCPP_BUILTIN (588937, 0, 7); // random
	qc::ad_SUB_AttackFinished (self, 1.0f + F (OFS_RETURN));
	// };
}

// ad/ad_mon_wraith.qc:545
void ad_wraith_magicC2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC2);
	// void() ad_wraith_magicC2 =[ $magicC2, ad_wraith_magicC3 ] {ad_ai_face();};
	self.state (41.0f, G->ad_wraith_magicC3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_wraith.qc:546
void ad_wraith_magicC3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC3);
	// void() ad_wraith_magicC3 =[ $magicC3, ad_wraith_magicC4 ] {ad_wraith_nailball('15 33 16',0);};
	self.state (42.0f, G->ad_wraith_magicC4);
	qc::ad_wraith_nailball (self, glm::vec3 (15.0f, 33.0f, 16.0f), 0.0f);
}

// ad/ad_mon_wraith.qc:547
void ad_wraith_magicC4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC4);
	// void() ad_wraith_magicC4 =[ $magicC4, ad_wraith_magicC5 ] {ad_wraith_nailball('4 28 24',1);};
	self.state (43.0f, G->ad_wraith_magicC5);
	qc::ad_wraith_nailball (self, glm::vec3 (4.0f, 28.0f, 24.0f), 1.0f);
}

// ad/ad_mon_wraith.qc:548
void ad_wraith_magicC5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC5);
	// void() ad_wraith_magicC5 =[ $magicC5, ad_wraith_magicC6 ] {ad_wraith_nailball('-6 20 24',2);};
	self.state (44.0f, G->ad_wraith_magicC6);
	qc::ad_wraith_nailball (self, glm::vec3 (-6.0f, 20.0f, 24.0f), 2.0f);
}

// ad/ad_mon_wraith.qc:549
void ad_wraith_magicC6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC6);
	// void() ad_wraith_magicC6 =[ $magicC6, ad_wraith_magicC7 ] {ad_wraith_nailball('-10 16 20',3);};
	self.state (45.0f, G->ad_wraith_magicC7);
	qc::ad_wraith_nailball (self, glm::vec3 (-10.0f, 16.0f, 20.0f), 3.0f);
}

// ad/ad_mon_wraith.qc:550
void ad_wraith_magicC7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC7);
	// void() ad_wraith_magicC7 =[ $magicC7, ad_wraith_magicC8 ] {ad_wraith_nailball('6 16 14',4);};
	self.state (46.0f, G->ad_wraith_magicC8);
	qc::ad_wraith_nailball (self, glm::vec3 (6.0f, 16.0f, 14.0f), 4.0f);
}

// ad/ad_mon_wraith.qc:551
void ad_wraith_magicC8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC8);
	// void() ad_wraith_magicC8 =[ $magicC8, ad_wraith_magicC9 ] {ad_wraith_nailball('14 16 10',5);};
	self.state (47.0f, G->ad_wraith_magicC9);
	qc::ad_wraith_nailball (self, glm::vec3 (14.0f, 16.0f, 10.0f), 5.0f);
}

// ad/ad_mon_wraith.qc:552
void ad_wraith_magicC9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC9);
	// void() ad_wraith_magicC9 =[ $magicC9, ad_wraith_magicC10 ] {ad_wraith_nailball('54 5 6',6);};
	self.state (48.0f, G->ad_wraith_magicC10);
	qc::ad_wraith_nailball (self, glm::vec3 (54.0f, 5.0f, 6.0f), 6.0f);
}

// ad/ad_mon_wraith.qc:553
void ad_wraith_magicC10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC10);
	// void() ad_wraith_magicC10 =[ $magicC10, ad_wraith_magicC11 ] {
	self.state (49.0f, G->ad_wraith_magicC11);
	// ad_wraith_finish_attachment();
	qc::ad_wraith_finish_attachment (self);
	// ad_wraith_firenails('60 4 14');
	qc::ad_wraith_firenails (self, glm::vec3 (60.0f, 4.0f, 14.0f));
	// };
}

// ad/ad_mon_wraith.qc:557
void ad_wraith_magicC11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC11);
	// void() ad_wraith_magicC11 =[ $magicC11, ad_wraith_magicC12 ] {ad_monster_idle_sound();};
	self.state (50.0f, G->ad_wraith_magicC12);
	qc::ad_monster_idle_sound (self);
}

// ad/ad_mon_wraith.qc:558
void ad_wraith_magicC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC12);
	// void() ad_wraith_magicC12 =[ $magicC12, ad_wraith_magicC13 ] {};
	game::self ().state (51.0f, G->ad_wraith_magicC13);
}

// ad/ad_mon_wraith.qc:559
void ad_wraith_magicC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC13);
	// void() ad_wraith_magicC13 =[ $magicC13, ad_wraith_magicC14 ] {};
	game::self ().state (52.0f, G->ad_wraith_magicC14);
}

// ad/ad_mon_wraith.qc:560
void ad_wraith_magicC14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC14);
	// void() ad_wraith_magicC14 =[ $magicC14, ad_wraith_magicC15 ] {ad_ai_face();};
	self.state (53.0f, G->ad_wraith_magicC15);
	qc::ad_ai_face (self);
}

// ad/ad_mon_wraith.qc:561
void ad_wraith_magicC15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicC15);
	// void() ad_wraith_magicC15 =[ $magicC15, ad_wraith_run1 ] {ad_ai_face();};
	self.state (54.0f, G->ad_wraith_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_wraith.qc:570
void ad_Setup_WraithEgg (Ent self, glm::vec3 ad_eggofs, float ad_eggframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_WraithEgg);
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
		self->ad_attachment.set (&qfields::state, G->TRUE_);
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// self.ad_attachment.skin = ad_BALL_SPIDER_COL1;
		self->ad_attachment.set (&qfields::skin, G->TRUE_);
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// sound (self, ad_CHAN_WEAPON, "wraith/attack3.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::wraith_attack3_wav, 1.0f, G->TRUE_);
		// self.skin = self.ad_exactskin + 1;
		self.set (&qfields::skin, self->ad_exactskin + 1.0f);
		// self.alpha = ad_WRAITH_ALPHAFIRE;
		self.set (&qfields::alpha, G->TRUE_);
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_eggofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_eggofs);
	// setorigin(self.ad_attachment, ad_org);
	bi::setorigin (self->ad_attachment, ad_org);
	// self.ad_attachment.angles = self.angles;
	self->ad_attachment.set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = ad_eggframe;
	self->ad_attachment.set (&qfields::frame, ad_eggframe);
	// };
}

// ad/ad_mon_wraith.qc:608
void ad_wraith_minion1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_minion1);
	// void() ad_wraith_minion1 =[ $magicB1, ad_wraith_magicB2 ] {ad_ai_face();};
	self.state (27.0f, G->ad_wraith_magicB2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_wraith.qc:609
void ad_wraith_magicB2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB2);
	// void() ad_wraith_magicB2 =[ $magicB2, ad_wraith_magicB3 ] {ad_Setup_WraithEgg('20 2 12',0);};
	self.state (28.0f, G->ad_wraith_magicB3);
	qc::ad_Setup_WraithEgg (self, glm::vec3 (20.0f, 2.0f, 12.0f), 0.0f);
}

// ad/ad_mon_wraith.qc:610
void ad_wraith_magicB3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB3);
	// void() ad_wraith_magicB3 =[ $magicB3, ad_wraith_magicB4 ] {ad_Setup_WraithEgg('18 2 12',1);};
	self.state (29.0f, G->ad_wraith_magicB4);
	qc::ad_Setup_WraithEgg (self, glm::vec3 (18.0f, 2.0f, 12.0f), 1.0f);
}

// ad/ad_mon_wraith.qc:611
void ad_wraith_magicB4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB4);
	// void() ad_wraith_magicB4 =[ $magicB4, ad_wraith_magicB5 ] {ad_Setup_WraithEgg('20 2 12',2);};
	self.state (30.0f, G->ad_wraith_magicB5);
	qc::ad_Setup_WraithEgg (self, glm::vec3 (20.0f, 2.0f, 12.0f), 2.0f);
}

// ad/ad_mon_wraith.qc:612
void ad_wraith_magicB5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB5);
	// void() ad_wraith_magicB5 =[ $magicB5, ad_wraith_magicB6 ] {ad_Setup_WraithEgg('18 2 12',3);};
	self.state (31.0f, G->ad_wraith_magicB6);
	qc::ad_Setup_WraithEgg (self, glm::vec3 (18.0f, 2.0f, 12.0f), 3.0f);
}

// ad/ad_mon_wraith.qc:613
void ad_wraith_magicB6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB6);
	// void() ad_wraith_magicB6 =[ $magicB6, ad_wraith_magicB7 ] {ad_Setup_WraithEgg('20 2 12',4);};
	self.state (32.0f, G->ad_wraith_magicB7);
	qc::ad_Setup_WraithEgg (self, glm::vec3 (20.0f, 2.0f, 12.0f), 4.0f);
}

// ad/ad_mon_wraith.qc:614
void ad_wraith_magicB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB7);
	// void() ad_wraith_magicB7 =[ $magicB7, ad_wraith_magicB8 ] {ad_Setup_WraithEgg('18 2 12',5);};
	self.state (33.0f, G->ad_wraith_magicB8);
	qc::ad_Setup_WraithEgg (self, glm::vec3 (18.0f, 2.0f, 12.0f), 5.0f);
}

// ad/ad_mon_wraith.qc:615
void ad_wraith_magicB8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB8);
	// void() ad_wraith_magicB8 =[ $magicB8, ad_wraith_magicB9 ] {ad_Setup_WraithEgg('20 2 12',6);};
	self.state (34.0f, G->ad_wraith_magicB9);
	qc::ad_Setup_WraithEgg (self, glm::vec3 (20.0f, 2.0f, 12.0f), 6.0f);
}

// ad/ad_mon_wraith.qc:616
void ad_wraith_magicB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB9);
	// void() ad_wraith_magicB9 =[ $magicB9, ad_wraith_magicB10 ] {
	self.state (35.0f, G->ad_wraith_magicB10);
	// self.skin = self.ad_exactskin; // Not glowing anymore
	self.set (&qfields::skin, self->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA; // Fade out
	self.set (&qfields::alpha, G->VR_SLAP_RADIAL_);
	// ad_wraith_finish_attachment();
	qc::ad_wraith_finish_attachment (self);
	// ad_Create_Egg('20 2 12');
	qc::ad_Create_Egg (self, glm::vec3 (20.0f, 2.0f, 12.0f));
	// ad_particle_explode(self.origin, 30, 2, self.ad_part_style, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode (self, self->origin, 30.0f, 2.0f, self->ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// };
}

// ad/ad_mon_wraith.qc:625
void ad_wraith_magicB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB10);
	// void() ad_wraith_magicB10 =[ $magicB10, ad_wraith_magicB11 ] {};
	game::self ().state (36.0f, G->ad_wraith_magicB11);
}

// ad/ad_mon_wraith.qc:626
void ad_wraith_magicB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB11);
	// void() ad_wraith_magicB11 =[ $magicB11, ad_wraith_magicB12 ] {};
	game::self ().state (37.0f, G->ad_wraith_magicB12);
}

// ad/ad_mon_wraith.qc:627
void ad_wraith_magicB12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB12);
	// void() ad_wraith_magicB12 =[ $magicB12, ad_wraith_magicB13 ] {ad_ai_face();};
	self.state (38.0f, G->ad_wraith_magicB13);
	qc::ad_ai_face (self);
}

// ad/ad_mon_wraith.qc:628
void ad_wraith_magicB13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magicB13);
	// void() ad_wraith_magicB13 =[ $magicB13, ad_wraith_run1 ] {ad_ai_face();};
	self.state (39.0f, G->ad_wraith_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_wraith.qc:632
void ad_wraith_magic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magic);
	float t0, t1;
	int ad_truetarg, ad_miniondef;
	// ad_wraith_create_attachment();
	qc::ad_wraith_create_attachment (self);
	// ad_truetarg = ad_SUB_entEnemyTarget();
	ad_truetarg = qc::ad_SUB_entEnemyTarget (self).ofs ();
	// if (self.spawnflags & ad_MON_WRAITH_SPIDERS && !self.ad_minion_active) {
	t0 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !self->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_wraithminion");
		ad_miniondef = bi::find (G->world, fld::classname, qstr::monster_wraithminion).ofs ();
		// if (ad_miniondef.ad_classtype == ad_CT_CACHESPIDER) ad_setup_minionsupport();
		if (E (ad_miniondef)->ad_classtype == G->ad_CT_CACHESPIDER)
		{
			qc::ad_setup_minionsupport (self);
			// else {
			// dprint("\b[WRAITH]\b Cannot find spider template!\n");
		}
		else
		{
			bi::dprint (qstr::cannot_find_spider_template_nl);
			// self.spawnflags = self.spawnflags - ad_MON_WRAITH_SPIDERS;
			self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.ad_poisonous = ad_FALSE;
			self.set (&qfields::ad_poisonous, 0.0f);
			// if (self.spawnflags & ad_MON_WRAITH_SCORPIONS && !self.ad_minion_active) {
		}
	}
	t0 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !self->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_wraithminion2");
		ad_miniondef = bi::find (G->world, fld::classname, qstr::monster_wraithminion2).ofs ();
		// if (ad_miniondef.ad_classtype == ad_CT_CACHESCORPION) ad_setup_minionsupport();
		if (E (ad_miniondef)->ad_classtype == G->ad_CT_CACHESCORPION)
		{
			qc::ad_setup_minionsupport (self);
			// else {
			// dprint("\b[WRAITH]\b Cannot find scorpion template!\n");
		}
		else
		{
			bi::dprint (qstr::cannot_find_scorpion_template_nl);
			// self.spawnflags = self.spawnflags - ad_MON_WRAITH_SCORPIONS;
			t1 = QF (QCPP_ADDRESS (self, fld::spawnflags, 589174));
			QCPP_STOREP (QI (t1), QI (self->spawnflags - G->VR_ATT_DAGGER_));
			// if (ad_truetarg.flags & ad_FL_CLIENT) {
		}
	}
	if ((float)((int)E (ad_truetarg)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.spawnflags & (ad_MON_WRAITH_SPIDERS | ad_MON_WRAITH_SCORPIONS)) {
		if ((float)((int)self->spawnflags & (int)6.0f) != 0.0f)
		{
			// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
			self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->TRUE_));
			// if (self.ad_minion_baseattack > 0 && self.ad_enemydist < ad_MON_RANGE_MELEE) ad_wraith_nails1();
			t0 = self->ad_minion_baseattack > 0.0f;
			if (QI (t0))
			{
				t1 = self->ad_enemydist < G->TOOCLOSE_CHARMER_DISTANCE_;
			}
			if (t0 && t1)
			{
				qc::ad_wraith_nails1 (self);
				// else {
				// if (ad_query_minionactive(self) == ad_TRUE) ad_wraith_minion1();
			}
			else
			{
				F (OFS_RETURN) = qc::ad_query_minionactive (self);
				if (F (OFS_RETURN) == G->TRUE_)
				{
					qc::ad_wraith_minion1 (self);
					// else ad_wraith_nails1();
				}
				else
				{
					qc::ad_wraith_nails1 (self);
					// else if (self.ad_attack_speed < time) ad_wraith_debuff1();
				}
			}
		}
		else if (self->ad_attack_speed < G->time)
		{
			qc::ad_wraith_debuff1 (self);
			// else if (ad_truetarg.ad_burning) ad_wraith_nails1();
		}
		else if (E (ad_truetarg)->ad_burning != 0.0f)
		{
			qc::ad_wraith_nails1 (self);
			// else {
			// if (random() < 0.7) ad_wraith_debuff1();
		}
		else
		{
			t0 = qbi::random () < 0.699999988f;
			if (QI (t0))
			{
				qc::ad_wraith_debuff1 (self);
				// else ad_wraith_nails1();
			}
			else
			{
				qc::ad_wraith_nails1 (self);
				// self.ad_attack_speed = ad_LARGE_TIMER;
			}
		}
		self.set (&qfields::ad_attack_speed, G->ad_LARGE_TIMER);
		// };
		return;
	}
	// else ad_wraith_nails1();
	qc::ad_wraith_nails1 (self);
	// };
}

// ad/ad_mon_wraith.qc:691
void ad_wraith_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA1);
	// void() ad_wraith_painA1 = [ $painA1, ad_wraith_painA2 ] {};
	game::self ().state (55.0f, G->ad_wraith_painA2);
}

// ad/ad_mon_wraith.qc:692
void ad_wraith_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA2);
	// void() ad_wraith_painA2 = [ $painA2, ad_wraith_painA3 ] {};
	game::self ().state (56.0f, G->ad_wraith_painA3);
}

// ad/ad_mon_wraith.qc:693
void ad_wraith_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA3);
	// void() ad_wraith_painA3 = [ $painA3, ad_wraith_painA4 ] {};
	game::self ().state (57.0f, G->ad_wraith_painA4);
}

// ad/ad_mon_wraith.qc:694
void ad_wraith_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA4);
	// void() ad_wraith_painA4 = [ $painA4, ad_wraith_painA5 ] {};
	game::self ().state (58.0f, G->ad_wraith_painA5);
}

// ad/ad_mon_wraith.qc:695
void ad_wraith_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA5);
	// void() ad_wraith_painA5 = [ $painA5, ad_wraith_painA6 ] {};
	game::self ().state (59.0f, G->ad_wraith_painA6);
}

// ad/ad_mon_wraith.qc:696
void ad_wraith_painA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painA6);
	// void() ad_wraith_painA6 = [ $painA6, ad_wraith_run1 ] {};
	game::self ().state (60.0f, G->ad_wraith_run1);
}

// ad/ad_mon_wraith.qc:700
void ad_wraith_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB1);
	// void() ad_wraith_painB1 = [ $painB1, ad_wraith_painB2 ] {};
	game::self ().state (61.0f, G->ad_wraith_painB2);
}

// ad/ad_mon_wraith.qc:701
void ad_wraith_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB2);
	// void() ad_wraith_painB2 = [ $painB2, ad_wraith_painB3 ] {};
	game::self ().state (62.0f, G->ad_wraith_painB3);
}

// ad/ad_mon_wraith.qc:702
void ad_wraith_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB3);
	// void() ad_wraith_painB3 = [ $painB3, ad_wraith_painB4 ] {};
	game::self ().state (63.0f, G->ad_wraith_painB4);
}

// ad/ad_mon_wraith.qc:703
void ad_wraith_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB4);
	// void() ad_wraith_painB4 = [ $painB4, ad_wraith_painB5 ] {};
	game::self ().state (64.0f, G->ad_wraith_painB5);
}

// ad/ad_mon_wraith.qc:704
void ad_wraith_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB5);
	// void() ad_wraith_painB5 = [ $painB5, ad_wraith_painB6 ] {};
	game::self ().state (65.0f, G->ad_wraith_painB6);
}

// ad/ad_mon_wraith.qc:705
void ad_wraith_painB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB6);
	// void() ad_wraith_painB6 = [ $painB6, ad_wraith_painB7 ] {};
	game::self ().state (66.0f, G->ad_wraith_painB7);
}

// ad/ad_mon_wraith.qc:706
void ad_wraith_painB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB7);
	// void() ad_wraith_painB7 = [ $painB7, ad_wraith_painB8 ] {};
	game::self ().state (67.0f, G->ad_wraith_painB8);
}

// ad/ad_mon_wraith.qc:707
void ad_wraith_painB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB8);
	// void() ad_wraith_painB8 = [ $painB8, ad_wraith_painB9 ] {};
	game::self ().state (68.0f, G->ad_wraith_painB9);
}

// ad/ad_mon_wraith.qc:708
void ad_wraith_painB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB9);
	// void() ad_wraith_painB9 = [ $painB9, ad_wraith_painB10 ] {};
	game::self ().state (69.0f, G->ad_wraith_painB10);
}

// ad/ad_mon_wraith.qc:709
void ad_wraith_painB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB10);
	// void() ad_wraith_painB10 = [ $painB10, ad_wraith_painB11 ] {};
	game::self ().state (70.0f, G->ad_wraith_painB11);
}

// ad/ad_mon_wraith.qc:710
void ad_wraith_painB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_painB11);
	// void() ad_wraith_painB11 = [ $painB11, ad_wraith_run1 ] {};
	game::self ().state (71.0f, G->ad_wraith_run1);
}

// ad/ad_mon_wraith.qc:714
void ad_wraith_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// self.skin = self.ad_exactskin;
	self.set (&qfields::skin, self->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA;
	self.set (&qfields::alpha, G->VR_SLAP_RADIAL_);
	// ad_wraith_finish_attachment();
	qc::ad_wraith_finish_attachment (self);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// if (random() < 0.85) ad_wraith_painA1 ();
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				qc::ad_wraith_painA1 ();
				// else {
				return;
			}
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_wraith_painB1 ();
			qc::ad_wraith_painB1 ();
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
			qc::ad_wraith_painB1 ();
		}
		// };
	}
}

// ad/ad_mon_wraith.qc:746
void ad_wraith_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death2);
	// void() ad_wraith_death2 =[ $death2, ad_wraith_death3] {};
	game::self ().state (73.0f, G->ad_wraith_death3);
}

// ad/ad_mon_wraith.qc:747
void ad_wraith_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death3);
	// void() ad_wraith_death3 =[ $death3, ad_wraith_death4] {};
	game::self ().state (74.0f, G->ad_wraith_death4);
}

// ad/ad_mon_wraith.qc:748
void ad_wraith_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death4);
	// void() ad_wraith_death4 =[ $death4, ad_wraith_death5] {};
	game::self ().state (75.0f, G->ad_wraith_death5);
}

// ad/ad_mon_wraith.qc:749
void ad_wraith_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death5);
	// void() ad_wraith_death5 =[ $death5, ad_wraith_death7] {};
	game::self ().state (76.0f, G->ad_wraith_death7);
}

// ad/ad_mon_wraith.qc:750
void ad_wraith_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death7);
	// void() ad_wraith_death7 =[ $death7, ad_wraith_death9] {};
	game::self ().state (78.0f, G->ad_wraith_death9);
}

// ad/ad_mon_wraith.qc:751
void ad_wraith_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death9);
	// void() ad_wraith_death9 =[ $death9, ad_wraith_death11] {};
	game::self ().state (80.0f, G->ad_wraith_death11);
}

// ad/ad_mon_wraith.qc:752
void ad_wraith_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death11);
	// void() ad_wraith_death11 =[ $death11, ad_wraith_death13] {};
	game::self ().state (82.0f, G->ad_wraith_death13);
}

// ad/ad_mon_wraith.qc:753
void ad_wraith_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death13);
	// void() ad_wraith_death13 =[ $death13, ad_wraith_death15] {};
	game::self ().state (84.0f, G->ad_wraith_death15);
}

// ad/ad_mon_wraith.qc:754
void ad_wraith_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_death15);
	// void() ad_wraith_death15 =[ $death15, ad_wraith_death15]
	game::self ().state (86.0f, G->ad_wraith_death15);
	// self.max_health = ad_MON_XYGIBVELOCITY;
	game::self ().set (&qfields::max_health, G->CONTENT_SOLID_);
	// ad_monster_ThrowGib();
	qc::ad_monster_ThrowGib ();
	// self.origin = self.origin + '0 0 24';
	game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	// ad_T_RadiusDamage (self, self, ad_DAMAGE_WRAITH, world, ad_IGNORECLASS);
	qc::ad_T_RadiusDamage (G->self, G->self, G->TOOCLOSE_CHARMER_DISTANCE_, G->world, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// if (ad_ext_dppart)
	if (G->ad_ext_dppart != 0.0f)
	{
		// pointparticles(particleeffectnum(ad_DPP_WRAITHEXPLODE), self.origin, '0 0 0', 1);
		bi::particleeffectnum (Str (G->ad_DPP_WRAITHEXPLODE));
		bi::pointparticles (F (OFS_RETURN), E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		// else {
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_TAREXPLOSION); // Hard coded explosion
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		// sound(self, ad_CHAN_WEAPON, ad_SOUND_REXP3, 1, ad_ATTN_NORM);
	}
	qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_REXP3), 1.0f, G->TRUE_);
	// self.nextthink = ad_LARGE_TIMER;
	game::self ().set (&qfields::nextthink, G->ad_LARGE_TIMER);
	// self.think = ad_SUB_Null;
	game::self ().set (&qfields::think, G->ad_SUB_Null);
	// ad_entity_hide(self);
	qc::ad_entity_hide (G->self);
	// };
}

// ad/ad_mon_wraith.qc:785
void ad_wraith_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// sound (self, ad_CHAN_VOICE, "wraith/death1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::wraith_death1_wav, 1.0f, G->TRUE_);
	// self.skin = self.ad_exactskin;
	game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA;
	game::self ().set (&qfields::alpha, G->VR_SLAP_RADIAL_);
	// ad_wraith_remove_attachment();
	qc::ad_wraith_remove_attachment (game::self ());
	// self.flags = self.flags | ad_FL_FLY;
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->TRUE_));
	// self.movetype = ad_MOVETYPE_FLY;
	game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// ad_wraith_death2();
	qc::ad_wraith_death2 ();
	// };
}

// ad/ad_mon_wraith.qc:809
void ad_monster_wraith ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_wraith);
	const Ent self = game::self ();
	float t0, t1;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_wraith.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_wraith_mdl);
	// self.ad_weaponglow = "progs/mon_wraith_glow.mdl";
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_wraith_glow_mdl);
	// self.ad_gib1mdl = "progs/gib_wraith1.mdl"; // Forearm
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_wraith1_mdl);
	// self.ad_gib2mdl = "progs/gib_wraith2.mdl"; // Hand/Claw
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_wraith2_mdl);
	// self.ad_gib3mdl = "progs/gib_wraith3.mdl"; // stump?
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_wraith3_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_weaponglow);  // Glowing halo effect
	bi::precache_model (self->ad_weaponglow);
	// precache_model (ad_MODEL_PROJ_WTRAIL);  // Hitscan blood bolt
	bi::precache_model (Str (G->ad_MODEL_PROJ_WTRAIL));
	// precache_model (ad_MODEL_PROJ_WBALL);  // ball growing 8 frames
	bi::precache_model (Str (G->ad_MODEL_PROJ_WBALL));
	// precache_model (ad_MODEL_PROJ_WEGG);  // ball turned into egg
	bi::precache_model (Str (G->ad_MODEL_PROJ_WEGG));
	// precache_model (ad_MODEL_PROJ_WSHELL);  // Gibs from Egg
	bi::precache_model (Str (G->ad_MODEL_PROJ_WSHELL));
	// precache_model (ad_MODEL_PROJ_WBONE);  // Bone nails (fire/scorpion)
	bi::precache_model (Str (G->ad_MODEL_PROJ_WBONE));
	// precache_model (ad_MODEL_PROJ_WPOISON); // Poison nails (spider)
	bi::precache_model (Str (G->ad_MODEL_PROJ_WPOISON));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_idle_sound = "wraith/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::wraith_idle1_wav);
	// self.ad_idle_sound2 = "wraith/idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::wraith_idle2_wav);
	// self.ad_idle_soundcom = "wraith/idle3.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::wraith_idle3_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound ("wraith/death1.wav");
	bi::precache_sound (qstr::wraith_death1_wav);
	// self.ad_pain_sound = "wraith/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::wraith_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("wraith/attack1.wav"); // HITSCAN bolt
	bi::precache_sound (qstr::wraith_attack1_wav);
	// precache_sound ("drole/r_explode.wav");
	bi::precache_sound (qstr::drole_r_explode_wav);
	// precache_model (ad_SBURST_FLAME);   // Flames
	bi::precache_model (Str (G->ad_SBURST_FLAME));
	// precache_sound ("wraith/attack2.wav"); // Nail/Bones
	bi::precache_sound (qstr::wraith_attack2_wav);
	// precache_sound ("wraith/attack3.wav"); // Minions
	bi::precache_sound (qstr::wraith_attack3_wav);
	// precache_sound ("wraith/bounce.wav"); // Egg bounce
	bi::precache_sound (qstr::wraith_bounce_wav);
	// self.ad_sight_sound = "wraith/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::wraith_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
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
	self.set (&qfields::ad_deathstring, qstr::was_shattered_by_a_wraith_nl);
	// self.ad_attack_offset = '30 2 8';  // Half way point
	self.set (&qfields::ad_attack_offset, glm::vec3 (30.0f, 2.0f, 8.0f));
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
	if (QI (t1))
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
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_wraith_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand1 ();
	QCPP_DONEG ();
}
void ad_wraith_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand2 ();
	QCPP_DONEG ();
}
void ad_wraith_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand3 ();
	QCPP_DONEG ();
}
void ad_wraith_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand4 ();
	QCPP_DONEG ();
}
void ad_wraith_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand5 ();
	QCPP_DONEG ();
}
void ad_wraith_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand6 ();
	QCPP_DONEG ();
}
void ad_wraith_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand7 ();
	QCPP_DONEG ();
}
void ad_wraith_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand8 ();
	QCPP_DONEG ();
}
void ad_wraith_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand9 ();
	QCPP_DONEG ();
}
void ad_wraith_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand10 ();
	QCPP_DONEG ();
}
void ad_wraith_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand11 ();
	QCPP_DONEG ();
}
void ad_wraith_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_stand12 ();
	QCPP_DONEG ();
}
void ad_wraith_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk1 ();
	QCPP_DONEG ();
}
void ad_wraith_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk2 ();
	QCPP_DONEG ();
}
void ad_wraith_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk3 ();
	QCPP_DONEG ();
}
void ad_wraith_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk4 ();
	QCPP_DONEG ();
}
void ad_wraith_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk5 ();
	QCPP_DONEG ();
}
void ad_wraith_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk6 ();
	QCPP_DONEG ();
}
void ad_wraith_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk7 ();
	QCPP_DONEG ();
}
void ad_wraith_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk8 ();
	QCPP_DONEG ();
}
void ad_wraith_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk9 ();
	QCPP_DONEG ();
}
void ad_wraith_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_walk10 ();
	QCPP_DONEG ();
}
void ad_wraith_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run1 ();
	QCPP_DONEG ();
}
void ad_wraith_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run2 ();
	QCPP_DONEG ();
}
void ad_wraith_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run3 ();
	QCPP_DONEG ();
}
void ad_wraith_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run4 ();
	QCPP_DONEG ();
}
void ad_wraith_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run5 ();
	QCPP_DONEG ();
}
void ad_wraith_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run6 ();
	QCPP_DONEG ();
}
void ad_wraith_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run7 ();
	QCPP_DONEG ();
}
void ad_wraith_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run8 ();
	QCPP_DONEG ();
}
void ad_wraith_run9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run9 ();
	QCPP_DONEG ();
}
void ad_wraith_run10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_run10 ();
	QCPP_DONEG ();
}
void ad_wraith_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_finish_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_finish_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_debuff_fade ()
{
	float* const qg = qcvm->globals;
	qc::ad_debuff_fade (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_debuff_chunk ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff_chunk (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_debuff_shrink ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff_shrink (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_fire_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_fire_touch (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_fire_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_fire_think (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_debuff_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff_explode (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_wraith_debuff_trail ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff_trail ();
	QCPP_DONEG ();
}
void ad_wraith_debuffball ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuffball (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_wraith_debuff ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_wraith_debuff1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff1 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA2 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA3 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA4 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA5 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA6 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA7 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA8 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA9 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA10 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA11 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA12 ();
	QCPP_DONEG ();
}
void ad_wraith_magicA13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA13 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicA14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicA14 ();
	QCPP_DONEG ();
}
void ad_wraith_nailball ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_nailball (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_wraith_firenails ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_firenails (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_wraith_nails1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_nails1 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC2 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC3 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC4 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC5 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC6 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC7 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC8 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC9 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC10 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC11 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC12 ();
	QCPP_DONEG ();
}
void ad_wraith_magicC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC13 ();
	QCPP_DONEG ();
}
void ad_wraith_magicC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC14 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicC15 (game::self ());
	QCPP_DONEG ();
}
void ad_Setup_WraithEgg ()
{
	float* const qg = qcvm->globals;
	qc::ad_Setup_WraithEgg (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_wraith_minion1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_minion1 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB2 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB3 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB4 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB5 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB6 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB7 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB8 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB9 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB10 ();
	QCPP_DONEG ();
}
void ad_wraith_magicB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB11 ();
	QCPP_DONEG ();
}
void ad_wraith_magicB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB12 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magicB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magicB13 (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_magic ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magic (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painA1 ();
	QCPP_DONEG ();
}
void ad_wraith_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painA2 ();
	QCPP_DONEG ();
}
void ad_wraith_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painA3 ();
	QCPP_DONEG ();
}
void ad_wraith_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painA4 ();
	QCPP_DONEG ();
}
void ad_wraith_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painA5 ();
	QCPP_DONEG ();
}
void ad_wraith_painA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painA6 ();
	QCPP_DONEG ();
}
void ad_wraith_painB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB1 ();
	QCPP_DONEG ();
}
void ad_wraith_painB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB2 ();
	QCPP_DONEG ();
}
void ad_wraith_painB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB3 ();
	QCPP_DONEG ();
}
void ad_wraith_painB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB4 ();
	QCPP_DONEG ();
}
void ad_wraith_painB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB5 ();
	QCPP_DONEG ();
}
void ad_wraith_painB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB6 ();
	QCPP_DONEG ();
}
void ad_wraith_painB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB7 ();
	QCPP_DONEG ();
}
void ad_wraith_painB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB8 ();
	QCPP_DONEG ();
}
void ad_wraith_painB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB9 ();
	QCPP_DONEG ();
}
void ad_wraith_painB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB10 ();
	QCPP_DONEG ();
}
void ad_wraith_painB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_painB11 ();
	QCPP_DONEG ();
}
void ad_wraith_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_wraith_death2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_death2 ();
	QCPP_DONEG ();
}
void ad_wraith_death3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_death3 ();
	QCPP_DONEG ();
}
void ad_wraith_death4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_death4 ();
	QCPP_DONEG ();
}
void ad_wraith_death5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_death5 ();
	QCPP_DONEG ();
}
void ad_wraith_death7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_death7 ();
	QCPP_DONEG ();
}
void ad_wraith_death9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_death9 ();
	QCPP_DONEG ();
}
void ad_wraith_death11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_death11 ();
	QCPP_DONEG ();
}
void ad_wraith_death13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_death13 ();
	QCPP_DONEG ();
}
void ad_wraith_death15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_death15 ();
	QCPP_DONEG ();
}
void ad_wraith_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_die ();
	QCPP_DONEG ();
}
void ad_monster_wraith ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_wraith ();
	QCPP_DONEG ();
}
} // namespace qct
