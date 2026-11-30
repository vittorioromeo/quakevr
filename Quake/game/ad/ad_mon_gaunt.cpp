// ad_mon_gaunt.cpp -- the game code of QuakeC's ad/ad_mon_gaunt.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_gaunt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_gaunt.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int pointcontents = 36;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_gauntwings = 15643;
constexpr int ad_gaunt_create_attachment = 15644;
constexpr int ad_gaunt_finish_attachment = 15645;
constexpr int ad_gaunt_remove_attachment = 15646;
constexpr int ad_gaunt_update_attachment = 15647;
constexpr int ad_gaunt_idle1 = 15648;
constexpr int ad_gaunt_idle2 = 15649;
constexpr int ad_gaunt_idle3 = 15650;
constexpr int ad_gaunt_idle4 = 15651;
constexpr int ad_gaunt_idle5 = 15652;
constexpr int ad_gaunt_idle6 = 15653;
constexpr int ad_gaunt_idle7 = 15654;
constexpr int ad_gaunt_idle8 = 15655;
constexpr int ad_gaunt_idle9 = 15656;
constexpr int ad_gaunt_idle10 = 15657;
constexpr int ad_gaunt_idle11 = 15658;
constexpr int ad_gaunt_idle12 = 15659;
constexpr int ad_gaunt_idle13 = 15660;
constexpr int ad_gaunt_idle14 = 15661;
constexpr int ad_gaunt_idle15 = 15662;
constexpr int ad_gaunt_idle16 = 15663;
constexpr int ad_gaunt_idle17 = 15664;
constexpr int ad_gaunt_idle18 = 15665;
constexpr int ad_gaunt_idle19 = 15666;
constexpr int ad_gaunt_idle20 = 15667;
constexpr int ad_gaunt_walk1 = 15668;
constexpr int ad_gaunt_walk2 = 15669;
constexpr int ad_gaunt_walk3 = 15670;
constexpr int ad_gaunt_walk4 = 15671;
constexpr int ad_gaunt_walk5 = 15672;
constexpr int ad_gaunt_walk6 = 15673;
constexpr int ad_gaunt_walk7 = 15674;
constexpr int ad_gaunt_walk8 = 15675;
constexpr int ad_gaunt_walk9 = 15676;
constexpr int ad_gaunt_walk10 = 15677;
constexpr int ad_gaunt_walk11 = 15678;
constexpr int ad_gaunt_walk12 = 15679;
constexpr int ad_gaunt_walk13 = 15680;
constexpr int ad_gaunt_walk14 = 15681;
constexpr int ad_gaunt_walk15 = 15682;
constexpr int ad_gaunt_walk16 = 15683;
constexpr int ad_gaunt_walk17 = 15684;
constexpr int ad_gaunt_walk18 = 15685;
constexpr int ad_gaunt_walk19 = 15686;
constexpr int ad_gaunt_walk20 = 15687;
constexpr int ad_gaunt_run1 = 15688;
constexpr int ad_gaunt_run2 = 15689;
constexpr int ad_gaunt_run3 = 15690;
constexpr int ad_gaunt_run4 = 15691;
constexpr int ad_gaunt_run5 = 15692;
constexpr int ad_gaunt_run6 = 15693;
constexpr int ad_gaunt_run7 = 15694;
constexpr int ad_gaunt_run8 = 15695;
constexpr int ad_gaunt_run9 = 15696;
constexpr int ad_gaunt_run10 = 15697;
constexpr int ad_gaunt_run11 = 15698;
constexpr int ad_gaunt_run12 = 15699;
constexpr int ad_gaunt_run13 = 15700;
constexpr int ad_gaunt_run14 = 15701;
constexpr int ad_gaunt_run15 = 15702;
constexpr int ad_gaunt_run16 = 15703;
constexpr int ad_gaunt_run17 = 15704;
constexpr int ad_gaunt_run18 = 15705;
constexpr int ad_gaunt_run19 = 15706;
constexpr int ad_gaunt_run20 = 15707;
constexpr int ad_gaunt_plasma = 15708;
constexpr int ad_gaunt_fire1 = 15709;
constexpr int ad_gaunt_fire2 = 15710;
constexpr int ad_gaunt_fire3 = 15711;
constexpr int ad_gaunt_fire4 = 15712;
constexpr int ad_gaunt_fire5 = 15713;
constexpr int ad_gaunt_fire6 = 15714;
constexpr int ad_gaunt_fire7 = 15715;
constexpr int ad_gaunt_fire8 = 15716;
constexpr int ad_gaunt_fire9 = 15717;
constexpr int ad_gaunt_fire10 = 15718;
constexpr int ad_gaunt_fire11 = 15719;
constexpr int ad_gaunt_fire12 = 15720;
constexpr int ad_gaunt_fire13 = 15721;
constexpr int ad_gaunt_fire14 = 15722;
constexpr int ad_gaunt_fire15 = 15723;
constexpr int ad_gaunt_fire16 = 15724;
constexpr int ad_gaunt_fire17 = 15725;
constexpr int ad_gaunt_fire18 = 15726;
constexpr int ad_gaunt_fire19 = 15727;
constexpr int ad_gaunt_fire20 = 15728;
constexpr int ad_gaunt_perch1 = 15729;
constexpr int ad_gaunt_perch2 = 15730;
constexpr int ad_gaunt_perch3 = 15731;
constexpr int ad_gaunt_perch4 = 15732;
constexpr int ad_gaunt_perch5 = 15733;
constexpr int ad_gaunt_perch6 = 15734;
constexpr int ad_gaunt_perch7 = 15735;
constexpr int ad_gaunt_perch8 = 15736;
constexpr int ad_gaunt_perch9 = 15737;
constexpr int ad_gaunt_perch10 = 15738;
constexpr int ad_gaunt_perch11 = 15739;
constexpr int ad_gaunt_perch12 = 15740;
constexpr int ad_gaunt_perch13 = 15741;
constexpr int ad_gaunt_perch14 = 15742;
constexpr int ad_gaunt_perch15 = 15743;
constexpr int ad_gaunt_perch16 = 15744;
constexpr int ad_gaunt_wakeup1 = 15745;
constexpr int ad_gaunt_wakeup2 = 15746;
constexpr int ad_gaunt_wakeup3 = 15747;
constexpr int ad_gaunt_wakeup4 = 15748;
constexpr int ad_gaunt_wakeup5 = 15749;
constexpr int ad_gaunt_wakeup6 = 15750;
constexpr int ad_gaunt_wakeup7 = 15751;
constexpr int ad_gaunt_wakeup8 = 15752;
constexpr int ad_gaunt_wakeup = 15753;
constexpr int ad_gaunt_minwake = 15754;
constexpr int ad_gaunt_painA1 = 15755;
constexpr int ad_gaunt_painA2 = 15756;
constexpr int ad_gaunt_painA3 = 15757;
constexpr int ad_gaunt_painA4 = 15758;
constexpr int ad_gaunt_painA5 = 15759;
constexpr int ad_gaunt_painA6 = 15760;
constexpr int ad_gaunt_painB1 = 15761;
constexpr int ad_gaunt_painB2 = 15762;
constexpr int ad_gaunt_painB3 = 15763;
constexpr int ad_gaunt_painB4 = 15764;
constexpr int ad_gaunt_painB5 = 15765;
constexpr int ad_gaunt_pain = 15766;
constexpr int ad_gaunt_deathA1 = 15767;
constexpr int ad_gaunt_deathA2 = 15768;
constexpr int ad_gaunt_deathA3 = 15769;
constexpr int ad_gaunt_deathA4 = 15770;
constexpr int ad_gaunt_deathA5 = 15771;
constexpr int ad_gaunt_deathA6 = 15772;
constexpr int ad_gaunt_deathA7 = 15773;
constexpr int ad_gaunt_deathA8 = 15774;
constexpr int ad_gaunt_deathB1 = 15775;
constexpr int ad_gaunt_deathB2 = 15776;
constexpr int ad_gaunt_deathB3 = 15777;
constexpr int ad_gaunt_deathB4 = 15778;
constexpr int ad_gaunt_deathB5 = 15779;
constexpr int ad_gaunt_deathB6 = 15780;
constexpr int ad_gaunt_deathB7 = 15781;
constexpr int ad_gaunt_deathB8 = 15782;
constexpr int ad_gaunt_die = 15783;
constexpr int ad_monster_gaunt = 15784;
constexpr int ad_monster_judgeminion = 15785;
constexpr int ad_setup_gaunt = 15786;
constexpr int ad_minion_gaunt = 15787;
constexpr int ad_monster_polyp = 15788;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_gaunt.qc:50
void ad_gauntwings ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gauntwings, 6);
	// { sound(self, ad_CHAN_ITEM, "gaunt/wings1.wav", 1, ad_ATTN_IDLE); };
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69188, "gaunt/wings1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(568179, 5, qct::sound);
}

// ad/ad_mon_gaunt.qc:56
void ad_gaunt_create_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_create_attachment, 2);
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
		// self.ad_attachment.mdl = self.ad_weaponglow;
		Ent (self->ad_attachment).set (&qfields::mdl, self->ad_weaponglow);
		// if (self.ad_poisonous) self.ad_attachment.skin = 1;
		if (self->ad_poisonous != 0.0f)
		{
			Ent (self->ad_attachment).set (&qfields::skin, 1.0f);
		}
		// };
	}
}

// ad/ad_mon_gaunt.qc:69
void ad_gaunt_finish_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_finish_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		Ent (self->ad_attachment).set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_gaunt.qc:78
void ad_gaunt_remove_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_remove_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		Ent (self->ad_attachment).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_gaunt.qc:87
void ad_gaunt_update_attachment (float ad_elecframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_update_attachment, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_attachment) ad_gaunt_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_gaunt_create_attachment();
	}
	// if (ad_elecframe == 0) {
	if (ad_elecframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
		// self.ad_pain_finished = time + 1.2;  //don't go into pain whilst firing
		self.set (&qfields::ad_pain_finished, G->time + 1.20000005f);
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
		// sound (self, ad_CHAN_WEAPON, "gaunt/plasma_start.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69189, "gaunt/plasma_start.wav"), 1.0f, G->TRUE_);
	}
	// ad_ai_face();     // Turn towards enemy
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
	// self.ad_attachment.angles = self.angles;
	Ent (self->ad_attachment).set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = ad_elecframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_elecframe);
	// };
}

// ad/ad_mon_gaunt.qc:110
void ad_gaunt_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle1, 2);
	// void() ad_gaunt_idle1 = [ $hover1, ad_gaunt_idle2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(24.0f, G->ad_gaunt_idle2);
	QCPP_CALL(568275, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(568276, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:111
void ad_gaunt_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle2, 2);
	// void() ad_gaunt_idle2 = [ $hover2, ad_gaunt_idle3 ] {ad_ai_stand();};
	QCPP_STATE(25.0f, G->ad_gaunt_idle3);
	QCPP_CALL(568279, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:112
void ad_gaunt_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle3, 2);
	// void() ad_gaunt_idle3 = [ $hover3, ad_gaunt_idle4 ] {ad_ai_stand();};
	QCPP_STATE(26.0f, G->ad_gaunt_idle4);
	QCPP_CALL(568282, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:113
void ad_gaunt_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle4, 2);
	// void() ad_gaunt_idle4 = [ $hover4, ad_gaunt_idle5 ] {ad_ai_stand();};
	QCPP_STATE(27.0f, G->ad_gaunt_idle5);
	QCPP_CALL(568285, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:114
void ad_gaunt_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle5, 2);
	// void() ad_gaunt_idle5 = [ $hover5, ad_gaunt_idle6 ] {ad_gauntwings();ad_ai_stand();};
	QCPP_STATE(28.0f, G->ad_gaunt_idle6);
	QCPP_CALL(568288, 0, qct::ad_gauntwings);
	QCPP_CALL(568289, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:115
void ad_gaunt_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle6, 2);
	// void() ad_gaunt_idle6 = [ $hover6, ad_gaunt_idle7 ] {ad_ai_stand();};
	QCPP_STATE(29.0f, G->ad_gaunt_idle7);
	QCPP_CALL(568292, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:116
void ad_gaunt_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle7, 2);
	// void() ad_gaunt_idle7 = [ $hover7, ad_gaunt_idle8 ] {ad_ai_stand();};
	QCPP_STATE(30.0f, G->ad_gaunt_idle8);
	QCPP_CALL(568295, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:117
void ad_gaunt_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle8, 2);
	// void() ad_gaunt_idle8 = [ $hover8, ad_gaunt_idle9 ] {ad_ai_stand();};
	QCPP_STATE(31.0f, G->ad_gaunt_idle9);
	QCPP_CALL(568298, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:118
void ad_gaunt_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle9, 2);
	// void() ad_gaunt_idle9 = [ $hover9, ad_gaunt_idle10 ] {ad_ai_stand();};
	QCPP_STATE(32.0f, G->ad_gaunt_idle10);
	QCPP_CALL(568301, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:119
void ad_gaunt_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle10, 2);
	// void() ad_gaunt_idle10 = [ $hover10, ad_gaunt_idle11 ] {ad_ai_stand();};
	QCPP_STATE(33.0f, G->ad_gaunt_idle11);
	QCPP_CALL(568304, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:120
void ad_gaunt_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle11, 2);
	// void() ad_gaunt_idle11 = [ $hover11, ad_gaunt_idle12 ] {ad_ai_stand();};
	QCPP_STATE(34.0f, G->ad_gaunt_idle12);
	QCPP_CALL(568307, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:121
void ad_gaunt_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle12, 2);
	// void() ad_gaunt_idle12 = [ $hover12, ad_gaunt_idle13 ] {ad_ai_stand();};
	QCPP_STATE(35.0f, G->ad_gaunt_idle13);
	QCPP_CALL(568310, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:122
void ad_gaunt_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle13, 2);
	// void() ad_gaunt_idle13 = [ $hover13, ad_gaunt_idle14 ] {ad_ai_stand();};
	QCPP_STATE(36.0f, G->ad_gaunt_idle14);
	QCPP_CALL(568313, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:123
void ad_gaunt_idle14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle14, 2);
	// void() ad_gaunt_idle14 = [ $hover14, ad_gaunt_idle15 ] {ad_ai_stand();};
	QCPP_STATE(37.0f, G->ad_gaunt_idle15);
	QCPP_CALL(568316, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:124
void ad_gaunt_idle15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle15, 2);
	// void() ad_gaunt_idle15 = [ $hover15, ad_gaunt_idle16 ] {ad_gauntwings();ad_ai_stand();};
	QCPP_STATE(38.0f, G->ad_gaunt_idle16);
	QCPP_CALL(568319, 0, qct::ad_gauntwings);
	QCPP_CALL(568320, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:125
void ad_gaunt_idle16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle16, 2);
	// void() ad_gaunt_idle16 = [ $hover16, ad_gaunt_idle17 ] {ad_ai_stand();};
	QCPP_STATE(39.0f, G->ad_gaunt_idle17);
	QCPP_CALL(568323, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:126
void ad_gaunt_idle17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle17, 2);
	// void() ad_gaunt_idle17 = [ $hover17, ad_gaunt_idle18 ] {ad_ai_stand();};
	QCPP_STATE(40.0f, G->ad_gaunt_idle18);
	QCPP_CALL(568326, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:127
void ad_gaunt_idle18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle18, 2);
	// void() ad_gaunt_idle18 = [ $hover18, ad_gaunt_idle19 ] {ad_ai_stand();};
	QCPP_STATE(41.0f, G->ad_gaunt_idle19);
	QCPP_CALL(568329, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:128
void ad_gaunt_idle19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle19, 2);
	// void() ad_gaunt_idle19 = [ $hover19, ad_gaunt_idle20 ] {ad_ai_stand();};
	QCPP_STATE(42.0f, G->ad_gaunt_idle20);
	QCPP_CALL(568332, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:129
void ad_gaunt_idle20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_idle20, 2);
	// void() ad_gaunt_idle20 = [ $hover20, ad_gaunt_idle1 ] {ad_ai_stand();};
	QCPP_STATE(43.0f, G->ad_gaunt_idle1);
	QCPP_CALL(568335, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:132
void ad_gaunt_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk1, 2);
	// void() ad_gaunt_walk1 = [ $hover1, ad_gaunt_walk2 ] {ad_monster_idle_sound();ad_ai_walk(8);};
	QCPP_STATE(24.0f, G->ad_gaunt_walk2);
	QCPP_CALL(568338, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568340, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:133
void ad_gaunt_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk2, 3);
	// void() ad_gaunt_walk2 = [ $hover2, ad_gaunt_walk3 ] {ad_ai_walk(8);};
	QCPP_STATE(25.0f, G->ad_gaunt_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568344, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:134
void ad_gaunt_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk3, 2);
	// void() ad_gaunt_walk3 = [ $hover3, ad_gaunt_walk4 ] {ad_gauntwings();ad_ai_walk(8);};
	QCPP_STATE(26.0f, G->ad_gaunt_walk4);
	QCPP_CALL(568347, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568349, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:135
void ad_gaunt_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk4, 3);
	// void() ad_gaunt_walk4 = [ $hover4, ad_gaunt_walk5 ] {ad_ai_walk(8);};
	QCPP_STATE(27.0f, G->ad_gaunt_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568353, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:136
void ad_gaunt_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk5, 3);
	// void() ad_gaunt_walk5 = [ $hover5, ad_gaunt_walk6 ] {ad_ai_walk(8);};
	QCPP_STATE(28.0f, G->ad_gaunt_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568357, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:137
void ad_gaunt_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk6, 3);
	// void() ad_gaunt_walk6 = [ $hover6, ad_gaunt_walk7 ] {ad_ai_walk(8);};
	QCPP_STATE(29.0f, G->ad_gaunt_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568361, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:138
void ad_gaunt_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk7, 3);
	// void() ad_gaunt_walk7 = [ $hover7, ad_gaunt_walk8 ] {ad_ai_walk(8);};
	QCPP_STATE(30.0f, G->ad_gaunt_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568365, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:139
void ad_gaunt_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk8, 3);
	// void() ad_gaunt_walk8 = [ $hover8, ad_gaunt_walk9 ] {ad_ai_walk(8);};
	QCPP_STATE(31.0f, G->ad_gaunt_walk9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568369, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:140
void ad_gaunt_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk9, 3);
	// void() ad_gaunt_walk9 = [ $hover9, ad_gaunt_walk10 ] {ad_ai_walk(8);};
	QCPP_STATE(32.0f, G->ad_gaunt_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568373, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:141
void ad_gaunt_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk10, 3);
	// void() ad_gaunt_walk10 = [ $hover10, ad_gaunt_walk11 ] {ad_ai_walk(8);};
	QCPP_STATE(33.0f, G->ad_gaunt_walk11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568377, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:142
void ad_gaunt_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk11, 3);
	// void() ad_gaunt_walk11 = [ $hover11, ad_gaunt_walk12 ] {ad_ai_walk(8);};
	QCPP_STATE(34.0f, G->ad_gaunt_walk12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568381, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:143
void ad_gaunt_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk12, 3);
	// void() ad_gaunt_walk12 = [ $hover12, ad_gaunt_walk13 ] {ad_ai_walk(8);};
	QCPP_STATE(35.0f, G->ad_gaunt_walk13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568385, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:144
void ad_gaunt_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk13, 3);
	// void() ad_gaunt_walk13 = [ $hover13, ad_gaunt_walk14 ] {ad_ai_walk(8);};
	QCPP_STATE(36.0f, G->ad_gaunt_walk14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568389, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:145
void ad_gaunt_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk14, 3);
	// void() ad_gaunt_walk14 = [ $hover14, ad_gaunt_walk15 ] {ad_ai_walk(8);};
	QCPP_STATE(37.0f, G->ad_gaunt_walk15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568393, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:146
void ad_gaunt_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk15, 2);
	// void() ad_gaunt_walk15 = [ $hover15, ad_gaunt_walk16 ] {ad_gauntwings();ad_ai_walk(8);};
	QCPP_STATE(38.0f, G->ad_gaunt_walk16);
	QCPP_CALL(568396, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568398, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:147
void ad_gaunt_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk16, 3);
	// void() ad_gaunt_walk16 = [ $hover16, ad_gaunt_walk17 ] {ad_ai_walk(8);};
	QCPP_STATE(39.0f, G->ad_gaunt_walk17);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568402, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:148
void ad_gaunt_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk17, 3);
	// void() ad_gaunt_walk17 = [ $hover17, ad_gaunt_walk18 ] {ad_ai_walk(8);};
	QCPP_STATE(40.0f, G->ad_gaunt_walk18);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568406, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:149
void ad_gaunt_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk18, 3);
	// void() ad_gaunt_walk18 = [ $hover18, ad_gaunt_walk19 ] {ad_ai_walk(8);};
	QCPP_STATE(41.0f, G->ad_gaunt_walk19);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568410, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:150
void ad_gaunt_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk19, 3);
	// void() ad_gaunt_walk19 = [ $hover19, ad_gaunt_walk20 ] {ad_ai_walk(8);};
	QCPP_STATE(42.0f, G->ad_gaunt_walk20);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568414, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:151
void ad_gaunt_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_walk20, 3);
	// void() ad_gaunt_walk20 = [ $hover20, ad_gaunt_walk1 ] {ad_ai_walk(8);};
	QCPP_STATE(43.0f, G->ad_gaunt_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568418, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gaunt.qc:154
void ad_gaunt_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run1, 2);
	float t0, t1, t2;
	// void() ad_gaunt_run1 = [ $hover1, ad_gaunt_run2 ] {ad_monster_idle_sound();
	QCPP_STATE(24.0f, G->ad_gaunt_run2);
	qc::ad_monster_idle_sound();
	// ad_gaunt_finish_attachment();
	qc::ad_gaunt_finish_attachment();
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

// ad/ad_mon_gaunt.qc:163
void ad_gaunt_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run2, 3);
	// void() ad_gaunt_run2 = [ $hover2, ad_gaunt_run3 ] {ad_ai_run(8);};
	QCPP_STATE(25.0f, G->ad_gaunt_run3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568447, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:164
void ad_gaunt_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run3, 3);
	// void() ad_gaunt_run3 = [ $hover3, ad_gaunt_run4 ] {ad_ai_run(8);};
	QCPP_STATE(26.0f, G->ad_gaunt_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568451, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:165
void ad_gaunt_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run4, 3);
	// void() ad_gaunt_run4 = [ $hover4, ad_gaunt_run5 ] {ad_ai_run(8);};
	QCPP_STATE(27.0f, G->ad_gaunt_run5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568455, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:166
void ad_gaunt_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run5, 2);
	// void() ad_gaunt_run5 = [ $hover5, ad_gaunt_run6 ] {ad_gauntwings();ad_ai_run(8);};
	QCPP_STATE(28.0f, G->ad_gaunt_run6);
	QCPP_CALL(568458, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568460, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:167
void ad_gaunt_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run6, 3);
	// void() ad_gaunt_run6 = [ $hover6, ad_gaunt_run7 ] {ad_ai_run(8);};
	QCPP_STATE(29.0f, G->ad_gaunt_run7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568464, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:168
void ad_gaunt_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run7, 3);
	// void() ad_gaunt_run7 = [ $hover7, ad_gaunt_run8 ] {ad_ai_run(8);};
	QCPP_STATE(30.0f, G->ad_gaunt_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568468, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:169
void ad_gaunt_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run8, 3);
	// void() ad_gaunt_run8 = [ $hover8, ad_gaunt_run9 ] {ad_ai_run(8);};
	QCPP_STATE(31.0f, G->ad_gaunt_run9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568472, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:170
void ad_gaunt_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run9, 3);
	// void() ad_gaunt_run9 = [ $hover9, ad_gaunt_run10 ] {ad_ai_run(8);};
	QCPP_STATE(32.0f, G->ad_gaunt_run10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568476, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:171
void ad_gaunt_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run10, 3);
	// void() ad_gaunt_run10 = [ $hover10, ad_gaunt_run11 ] {ad_ai_run(8);};
	QCPP_STATE(33.0f, G->ad_gaunt_run11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568480, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:172
void ad_gaunt_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run11, 3);
	// void() ad_gaunt_run11 = [ $hover11, ad_gaunt_run12 ] {ad_ai_run(8);};
	QCPP_STATE(34.0f, G->ad_gaunt_run12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568484, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:173
void ad_gaunt_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run12, 3);
	// void() ad_gaunt_run12 = [ $hover12, ad_gaunt_run13 ] {ad_ai_run(8);};
	QCPP_STATE(35.0f, G->ad_gaunt_run13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568488, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:174
void ad_gaunt_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run13, 3);
	// void() ad_gaunt_run13 = [ $hover13, ad_gaunt_run14 ] {ad_ai_run(8);};
	QCPP_STATE(36.0f, G->ad_gaunt_run14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568492, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:175
void ad_gaunt_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run14, 3);
	// void() ad_gaunt_run14 = [ $hover14, ad_gaunt_run15 ] {ad_ai_run(8);};
	QCPP_STATE(37.0f, G->ad_gaunt_run15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568496, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:176
void ad_gaunt_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run15, 2);
	// void() ad_gaunt_run15 = [ $hover15, ad_gaunt_run16 ] {ad_gauntwings();ad_ai_run(8);};
	QCPP_STATE(38.0f, G->ad_gaunt_run16);
	QCPP_CALL(568499, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568501, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:177
void ad_gaunt_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run16, 3);
	// void() ad_gaunt_run16 = [ $hover16, ad_gaunt_run17 ] {ad_ai_run(8);};
	QCPP_STATE(39.0f, G->ad_gaunt_run17);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568505, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:178
void ad_gaunt_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run17, 3);
	// void() ad_gaunt_run17 = [ $hover17, ad_gaunt_run18 ] {ad_ai_run(8);};
	QCPP_STATE(40.0f, G->ad_gaunt_run18);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568509, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:179
void ad_gaunt_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run18, 3);
	// void() ad_gaunt_run18 = [ $hover18, ad_gaunt_run19 ] {ad_ai_run(8);};
	QCPP_STATE(41.0f, G->ad_gaunt_run19);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568513, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:180
void ad_gaunt_run19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run19, 3);
	// void() ad_gaunt_run19 = [ $hover19, ad_gaunt_run20 ] {ad_ai_run(8);};
	QCPP_STATE(42.0f, G->ad_gaunt_run20);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568517, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:181
void ad_gaunt_run20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_run20, 3);
	// void() ad_gaunt_run20 = [ $hover20, ad_gaunt_run1 ] {ad_ai_run(8);};
	QCPP_STATE(43.0f, G->ad_gaunt_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568521, 1, qct::ad_ai_run);
}

// ad/ad_mon_gaunt.qc:188
void ad_gaunt_plasma ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_plasma, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_gaunt_plasma, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_gaunt_plasma.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "gaunt/plasma_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69190, "gaunt/plasma_fire.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_dir = normalize(ad_SUB_orgEnemyTarget() - self.origin);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dir = qbi::normalize(QV(OFS_RETURN) - self->origin);
	// self.ad_attack_speed = ad_SPEED_GAUNTBOLT + (ad_skill * ad_SPEED_GAUNTSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONGAUNT, self.ad_attack_speed);
	qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_MONGAUNT, self->ad_attack_speed);
	// };
}

// ad/ad_mon_gaunt.qc:205
void ad_gaunt_fire1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire1, 3);
	// void() ad_gaunt_fire1 = [ $attack1, ad_gaunt_fire2 ] {ad_gaunt_update_attachment(0);};
	QCPP_STATE(44.0f, G->ad_gaunt_fire2);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(568562, 1, qct::ad_gaunt_update_attachment);
}

// ad/ad_mon_gaunt.qc:206
void ad_gaunt_fire2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire2, 3);
	// void() ad_gaunt_fire2 = [ $attack2, ad_gaunt_fire3 ] {ad_gaunt_update_attachment(1);};
	QCPP_STATE(45.0f, G->ad_gaunt_fire3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(568566, 1, qct::ad_gaunt_update_attachment);
}

// ad/ad_mon_gaunt.qc:207
void ad_gaunt_fire3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire3, 3);
	// void() ad_gaunt_fire3 = [ $attack3, ad_gaunt_fire4 ] {ad_gaunt_update_attachment(2);};
	QCPP_STATE(46.0f, G->ad_gaunt_fire4);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(568570, 1, qct::ad_gaunt_update_attachment);
}

// ad/ad_mon_gaunt.qc:208
void ad_gaunt_fire4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire4, 3);
	// void() ad_gaunt_fire4 = [ $attack4, ad_gaunt_fire5 ] {ad_gaunt_update_attachment(3);};
	QCPP_STATE(47.0f, G->ad_gaunt_fire5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(568574, 1, qct::ad_gaunt_update_attachment);
}

// ad/ad_mon_gaunt.qc:209
void ad_gaunt_fire5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire5, 3);
	// void() ad_gaunt_fire5 = [ $attack5, ad_gaunt_fire6 ] {ad_gaunt_update_attachment(4);ad_gauntwings();};
	QCPP_STATE(48.0f, G->ad_gaunt_fire6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568578, 1, qct::ad_gaunt_update_attachment);
	QCPP_CALL(568579, 0, qct::ad_gauntwings);
}

// ad/ad_mon_gaunt.qc:210
void ad_gaunt_fire6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire6, 3);
	// void() ad_gaunt_fire6 = [ $attack6, ad_gaunt_fire7 ] {ad_gaunt_update_attachment(5);ad_gaunt_plasma();};
	QCPP_STATE(49.0f, G->ad_gaunt_fire7);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(568583, 1, qct::ad_gaunt_update_attachment);
	QCPP_CALL(568584, 0, qct::ad_gaunt_plasma);
}

// ad/ad_mon_gaunt.qc:211
void ad_gaunt_fire7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire7, 3);
	// void() ad_gaunt_fire7 = [ $attack7, ad_gaunt_fire8 ] {ad_gaunt_update_attachment(6);};
	QCPP_STATE(50.0f, G->ad_gaunt_fire8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(568588, 1, qct::ad_gaunt_update_attachment);
}

// ad/ad_mon_gaunt.qc:212
void ad_gaunt_fire8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire8, 3);
	// void() ad_gaunt_fire8 = [ $attack8, ad_gaunt_fire9 ] {ad_gaunt_update_attachment(7);ad_gaunt_plasma();};
	QCPP_STATE(51.0f, G->ad_gaunt_fire9);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(568592, 1, qct::ad_gaunt_update_attachment);
	QCPP_CALL(568593, 0, qct::ad_gaunt_plasma);
}

// ad/ad_mon_gaunt.qc:213
void ad_gaunt_fire9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire9, 3);
	// void() ad_gaunt_fire9 = [ $attack9, ad_gaunt_fire10 ] {ad_gaunt_update_attachment(8);};
	QCPP_STATE(52.0f, G->ad_gaunt_fire10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568597, 1, qct::ad_gaunt_update_attachment);
}

// ad/ad_mon_gaunt.qc:214
void ad_gaunt_fire10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire10, 2);
	// void() ad_gaunt_fire10 = [ $attack10, ad_gaunt_fire11 ] {ad_ai_face();
	QCPP_STATE(53.0f, G->ad_gaunt_fire11);
	qc::ad_ai_face();
	// if (ad_skill > ad_SKILL_NORMAL) ad_gaunt_plasma();
	if (G->ad_skill > G->TRUE_)
	{
		qc::ad_gaunt_plasma();
	}
	// ad_gaunt_finish_attachment();};
	qc::ad_gaunt_finish_attachment();
}

// ad/ad_mon_gaunt.qc:217
void ad_gaunt_fire11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire11, 2);
	// void() ad_gaunt_fire11 = [ $attack11, ad_gaunt_fire12 ] {};
	QCPP_STATE(54.0f, G->ad_gaunt_fire12);
}

// ad/ad_mon_gaunt.qc:218
void ad_gaunt_fire12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire12, 2);
	// void() ad_gaunt_fire12 = [ $attack12, ad_gaunt_fire13 ] {};
	QCPP_STATE(55.0f, G->ad_gaunt_fire13);
}

// ad/ad_mon_gaunt.qc:219
void ad_gaunt_fire13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire13, 2);
	// void() ad_gaunt_fire13 = [ $attack13, ad_gaunt_fire14 ] {};
	QCPP_STATE(56.0f, G->ad_gaunt_fire14);
}

// ad/ad_mon_gaunt.qc:220
void ad_gaunt_fire14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire14, 2);
	// void() ad_gaunt_fire14 = [ $attack14, ad_gaunt_fire15 ] {};
	QCPP_STATE(57.0f, G->ad_gaunt_fire15);
}

// ad/ad_mon_gaunt.qc:221
void ad_gaunt_fire15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire15, 2);
	// void() ad_gaunt_fire15 = [ $attack15, ad_gaunt_fire16 ] {ad_gauntwings();};
	QCPP_STATE(58.0f, G->ad_gaunt_fire16);
	QCPP_CALL(568615, 0, qct::ad_gauntwings);
}

// ad/ad_mon_gaunt.qc:222
void ad_gaunt_fire16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire16, 2);
	// void() ad_gaunt_fire16 = [ $attack16, ad_gaunt_fire17 ] {};
	QCPP_STATE(59.0f, G->ad_gaunt_fire17);
}

// ad/ad_mon_gaunt.qc:223
void ad_gaunt_fire17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire17, 2);
	// void() ad_gaunt_fire17 = [ $attack17, ad_gaunt_fire18 ] {};
	QCPP_STATE(60.0f, G->ad_gaunt_fire18);
}

// ad/ad_mon_gaunt.qc:224
void ad_gaunt_fire18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire18, 2);
	// void() ad_gaunt_fire18 = [ $attack18, ad_gaunt_fire19 ] {ad_ai_face();};
	QCPP_STATE(61.0f, G->ad_gaunt_fire19);
	QCPP_CALL(568622, 0, qct::ad_ai_face);
}

// ad/ad_mon_gaunt.qc:225
void ad_gaunt_fire19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire19, 2);
	// void() ad_gaunt_fire19 = [ $attack19, ad_gaunt_fire20 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_gaunt_fire20);
	QCPP_CALL(568625, 0, qct::ad_ai_face);
}

// ad/ad_mon_gaunt.qc:226
void ad_gaunt_fire20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_fire20, 2);
	// void() ad_gaunt_fire20 = [ $attack20, ad_gaunt_run1 ] {};
	QCPP_STATE(63.0f, G->ad_gaunt_run1);
}

// ad/ad_mon_gaunt.qc:231
void ad_gaunt_perch1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch1, 2);
	// void() ad_gaunt_perch1 = [ $perch1, ad_gaunt_perch2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_gaunt_perch2);
	QCPP_CALL(568630, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(568631, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:232
void ad_gaunt_perch2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch2, 2);
	// void() ad_gaunt_perch2 = [ $perch2, ad_gaunt_perch3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_gaunt_perch3);
	QCPP_CALL(568634, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:233
void ad_gaunt_perch3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch3, 2);
	// void() ad_gaunt_perch3 = [ $perch3, ad_gaunt_perch4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_gaunt_perch4);
	QCPP_CALL(568637, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:234
void ad_gaunt_perch4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch4, 2);
	// void() ad_gaunt_perch4 = [ $perch4, ad_gaunt_perch5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_gaunt_perch5);
	QCPP_CALL(568640, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:235
void ad_gaunt_perch5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch5, 2);
	// void() ad_gaunt_perch5 = [ $perch5, ad_gaunt_perch6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_gaunt_perch6);
	QCPP_CALL(568643, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:236
void ad_gaunt_perch6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch6, 2);
	// void() ad_gaunt_perch6 = [ $perch6, ad_gaunt_perch7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_gaunt_perch7);
	QCPP_CALL(568646, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:237
void ad_gaunt_perch7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch7, 2);
	// void() ad_gaunt_perch7 = [ $perch7, ad_gaunt_perch8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_gaunt_perch8);
	QCPP_CALL(568649, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:238
void ad_gaunt_perch8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch8, 2);
	// void() ad_gaunt_perch8 = [ $perch8, ad_gaunt_perch9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_gaunt_perch9);
	QCPP_CALL(568652, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:239
void ad_gaunt_perch9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch9, 2);
	// void() ad_gaunt_perch9 = [ $perch9, ad_gaunt_perch10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_gaunt_perch10);
	QCPP_CALL(568655, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:240
void ad_gaunt_perch10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch10, 2);
	// void() ad_gaunt_perch10 = [ $perch10, ad_gaunt_perch11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_gaunt_perch11);
	QCPP_CALL(568658, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:241
void ad_gaunt_perch11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch11, 2);
	// void() ad_gaunt_perch11 = [ $perch11, ad_gaunt_perch12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_gaunt_perch12);
	QCPP_CALL(568661, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:242
void ad_gaunt_perch12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch12, 2);
	// void() ad_gaunt_perch12 = [ $perch12, ad_gaunt_perch13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_gaunt_perch13);
	QCPP_CALL(568664, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:243
void ad_gaunt_perch13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch13, 2);
	// void() ad_gaunt_perch13 = [ $perch13, ad_gaunt_perch14 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_gaunt_perch14);
	QCPP_CALL(568667, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:244
void ad_gaunt_perch14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch14, 2);
	// void() ad_gaunt_perch14 = [ $perch14, ad_gaunt_perch15 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_gaunt_perch15);
	QCPP_CALL(568670, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:245
void ad_gaunt_perch15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch15, 2);
	// void() ad_gaunt_perch15 = [ $perch15, ad_gaunt_perch16 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_gaunt_perch16);
	QCPP_CALL(568673, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:246
void ad_gaunt_perch16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_perch16, 2);
	// void() ad_gaunt_perch16 = [ $perch16, ad_gaunt_perch1 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_gaunt_perch1);
	QCPP_CALL(568676, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gaunt.qc:250
void ad_gaunt_wakeup1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup1, 2);
	// void() ad_gaunt_wakeup1 = [ $launch1, ad_gaunt_wakeup2 ] {ad_monster_sightsound();};
	QCPP_STATE(16.0f, G->ad_gaunt_wakeup2);
	QCPP_CALL(568679, 0, qct::ad_monster_sightsound);
}

// ad/ad_mon_gaunt.qc:251
void ad_gaunt_wakeup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup2, 3);
	// void() ad_gaunt_wakeup2 = [ $launch2, ad_gaunt_wakeup3 ] {ad_ai_forward(4);};
	QCPP_STATE(17.0f, G->ad_gaunt_wakeup3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568683, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gaunt.qc:252
void ad_gaunt_wakeup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup3, 3);
	// void() ad_gaunt_wakeup3 = [ $launch3, ad_gaunt_wakeup4 ] {ad_ai_forward(4);};
	QCPP_STATE(18.0f, G->ad_gaunt_wakeup4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568687, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gaunt.qc:253
void ad_gaunt_wakeup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup4, 3);
	// void() ad_gaunt_wakeup4 = [ $launch4, ad_gaunt_wakeup5 ] {ad_ai_forward(4);};
	QCPP_STATE(19.0f, G->ad_gaunt_wakeup5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568691, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gaunt.qc:254
void ad_gaunt_wakeup5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup5, 3);
	// void() ad_gaunt_wakeup5 = [ $launch5, ad_gaunt_wakeup6 ] {ad_ai_forward(4);};
	QCPP_STATE(20.0f, G->ad_gaunt_wakeup6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568695, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gaunt.qc:255
void ad_gaunt_wakeup6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup6, 2);
	// void() ad_gaunt_wakeup6 = [ $launch6, ad_gaunt_wakeup7 ] {ad_gauntwings();ad_ai_forward(4);};
	QCPP_STATE(21.0f, G->ad_gaunt_wakeup7);
	QCPP_CALL(568698, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568700, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gaunt.qc:256
void ad_gaunt_wakeup7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup7, 3);
	// void() ad_gaunt_wakeup7 = [ $launch7, ad_gaunt_wakeup8 ] {ad_ai_forward(4);};
	QCPP_STATE(22.0f, G->ad_gaunt_wakeup8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568704, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gaunt.qc:257
void ad_gaunt_wakeup8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup8, 3);
	// void() ad_gaunt_wakeup8 = [ $launch8, ad_gaunt_run1 ] {
	QCPP_STATE(23.0f, G->ad_gaunt_run1);
	// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and warn other monsters
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(568708, 1, qct::ad_FoundHuntTarget);
	// };
}

// ad/ad_mon_gaunt.qc:263
void ad_gaunt_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_GAUNT_PERCH);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_spawnstatue = ad_FALSE;  // No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.use = ad_SUB_Null;    // no re-trigger
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.ad_th_stand = ad_gaunt_idle1;
	self.set (&qfields::ad_th_stand, G->ad_gaunt_idle1);
	// self.ad_th_walk = ad_gaunt_walk1;
	self.set (&qfields::ad_th_walk, G->ad_gaunt_walk1);
	// self.ad_th_run = ad_gaunt_run1;
	self.set (&qfields::ad_th_run, G->ad_gaunt_run1);
	// self.ad_th_missile = ad_gaunt_fire1;
	self.set (&qfields::ad_th_missile, G->ad_gaunt_fire1);
	// self.flags = self.flags | ad_FL_FLY;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->TRUE_));
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_pain_finished = time + 1.5;  // No pain
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// self.ad_attack_finished = 1.5 + random(); // No skill adjustment
	t0 = 1.5f + qbi::random();
	self.set (&qfields::ad_attack_finished, t0);
	// ad_gaunt_wakeup1();
	qc::ad_gaunt_wakeup1();
	// };
}

// ad/ad_mon_gaunt.qc:291
void ad_gaunt_minwake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_minwake, 3);
	const Ent self = game::self ();
	// void() ad_gaunt_minwake =[ $hover1, ad_gaunt_run1 ] {
	QCPP_STATE(24.0f, G->ad_gaunt_run1);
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
	// ad_monster_sightsound();
	qc::ad_monster_sightsound();
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_gaunt_idle1;
	self.set (&qfields::ad_th_stand, G->ad_gaunt_idle1);
	// self.ad_th_walk = ad_gaunt_walk1;
	self.set (&qfields::ad_th_walk, G->ad_gaunt_walk1);
	// self.ad_th_run = ad_gaunt_run1;
	self.set (&qfields::ad_th_run, G->ad_gaunt_run1);
	// self.ad_th_missile = ad_gaunt_fire1;
	self.set (&qfields::ad_th_missile, G->ad_gaunt_fire1);
	// };
}

// ad/ad_mon_gaunt.qc:314
void ad_gaunt_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painA1, 2);
	// void()  ad_gaunt_painA1 =[ $painA1, ad_gaunt_painA2 ] {};
	QCPP_STATE(82.0f, G->ad_gaunt_painA2);
}

// ad/ad_mon_gaunt.qc:315
void ad_gaunt_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painA2, 2);
	// void()  ad_gaunt_painA2 =[ $painA2, ad_gaunt_painA3 ] {};
	QCPP_STATE(83.0f, G->ad_gaunt_painA3);
}

// ad/ad_mon_gaunt.qc:316
void ad_gaunt_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painA3, 2);
	// void()  ad_gaunt_painA3 =[ $painA3, ad_gaunt_painA4 ] {};
	QCPP_STATE(84.0f, G->ad_gaunt_painA4);
}

// ad/ad_mon_gaunt.qc:317
void ad_gaunt_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painA4, 2);
	// void()  ad_gaunt_painA4 =[ $painA4, ad_gaunt_painA5 ] {};
	QCPP_STATE(85.0f, G->ad_gaunt_painA5);
}

// ad/ad_mon_gaunt.qc:318
void ad_gaunt_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painA5, 2);
	// void()  ad_gaunt_painA5 =[ $painA5, ad_gaunt_painA6 ] {};
	QCPP_STATE(86.0f, G->ad_gaunt_painA6);
}

// ad/ad_mon_gaunt.qc:319
void ad_gaunt_painA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painA6, 2);
	// void()  ad_gaunt_painA6 =[ $painA6, ad_gaunt_run1 ] {};
	QCPP_STATE(87.0f, G->ad_gaunt_run1);
}

// ad/ad_mon_gaunt.qc:322
void ad_gaunt_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painB1, 2);
	// void()  ad_gaunt_painB1 =[ $painB1, ad_gaunt_painB2 ] {};
	QCPP_STATE(88.0f, G->ad_gaunt_painB2);
}

// ad/ad_mon_gaunt.qc:323
void ad_gaunt_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painB2, 2);
	// void()  ad_gaunt_painB2 =[ $painB2, ad_gaunt_painB3 ] {};
	QCPP_STATE(89.0f, G->ad_gaunt_painB3);
}

// ad/ad_mon_gaunt.qc:324
void ad_gaunt_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painB3, 2);
	// void()  ad_gaunt_painB3 =[ $painB3, ad_gaunt_painB4 ] {};
	QCPP_STATE(90.0f, G->ad_gaunt_painB4);
}

// ad/ad_mon_gaunt.qc:325
void ad_gaunt_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painB4, 2);
	// void()  ad_gaunt_painB4 =[ $painB4, ad_gaunt_painB5 ] {};
	QCPP_STATE(91.0f, G->ad_gaunt_painB5);
}

// ad/ad_mon_gaunt.qc:326
void ad_gaunt_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_painB5, 2);
	// void()  ad_gaunt_painB5 =[ $painB5, ad_gaunt_run1 ] {};
	QCPP_STATE(92.0f, G->ad_gaunt_run1);
}

// ad/ad_mon_gaunt.qc:330
void ad_gaunt_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_pain, 4);
	const Ent self = game::self ();
	// if (self.spawnflags & ad_MON_GARGOYLE_PERCH) ad_gaunt_wakeup();
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_gaunt_wakeup();
		// };
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_attachment) ad_gaunt_finish_attachment();
	if (self->ad_attachment)
	{
		qc::ad_gaunt_finish_attachment();
	}
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			// if (self.lip < 0.4) ad_gaunt_painB1(); // Long
			if (self->lip < 0.400000006f)
			{
				qc::ad_gaunt_painB1();
				// };
				return;
			}
			// else ad_gaunt_painA1();    // Short
			qc::ad_gaunt_painA1();
		}
		// };
	}
}

// ad/ad_mon_gaunt.qc:352
void ad_gaunt_deathA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathA1, 2);
	// void() ad_gaunt_deathA1 = [ $deathA1, ad_gaunt_deathA2 ] {};
	QCPP_STATE(93.0f, G->ad_gaunt_deathA2);
}

// ad/ad_mon_gaunt.qc:353
void ad_gaunt_deathA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathA2, 2);
	// void() ad_gaunt_deathA2 = [ $deathA2, ad_gaunt_deathA3 ] {ad_monster_check_gib();};
	QCPP_STATE(94.0f, G->ad_gaunt_deathA3);
	QCPP_CALL(568833, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_gaunt.qc:354
void ad_gaunt_deathA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathA3, 2);
	// void() ad_gaunt_deathA3 = [ $deathA3, ad_gaunt_deathA4 ] {ad_monster_check_gib();
	QCPP_STATE(95.0f, G->ad_gaunt_deathA4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_gaunt.qc:356
void ad_gaunt_deathA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathA4, 2);
	// void() ad_gaunt_deathA4 = [ $deathA4, ad_gaunt_deathA5 ] {};
	QCPP_STATE(96.0f, G->ad_gaunt_deathA5);
}

// ad/ad_mon_gaunt.qc:357
void ad_gaunt_deathA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathA5, 2);
	// void() ad_gaunt_deathA5 = [ $deathA5, ad_gaunt_deathA6 ] {};
	QCPP_STATE(97.0f, G->ad_gaunt_deathA6);
}

// ad/ad_mon_gaunt.qc:358
void ad_gaunt_deathA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathA6, 2);
	// void() ad_gaunt_deathA6 = [ $deathA6, ad_gaunt_deathA7 ] {};
	QCPP_STATE(98.0f, G->ad_gaunt_deathA7);
}

// ad/ad_mon_gaunt.qc:359
void ad_gaunt_deathA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathA7, 2);
	// void() ad_gaunt_deathA7 = [ $deathA7, ad_gaunt_deathA8 ] {ad_monster_death_postcheck();};
	QCPP_STATE(99.0f, G->ad_gaunt_deathA8);
	QCPP_CALL(568847, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_gaunt.qc:360
void ad_gaunt_deathA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathA8, 2);
	// void() ad_gaunt_deathA8 = [ $deathA8, ad_gaunt_deathA8 ] {ad_monster_deadbody_check();};
	QCPP_STATE(100.0f, G->ad_gaunt_deathA8);
	QCPP_CALL(568850, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_gaunt.qc:363
void ad_gaunt_deathB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathB1, 2);
	// void() ad_gaunt_deathB1 = [ $deathB1, ad_gaunt_deathB2 ] {};
	QCPP_STATE(101.0f, G->ad_gaunt_deathB2);
}

// ad/ad_mon_gaunt.qc:364
void ad_gaunt_deathB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathB2, 2);
	// void() ad_gaunt_deathB2 = [ $deathB2, ad_gaunt_deathB3 ] {ad_monster_check_gib();};
	QCPP_STATE(102.0f, G->ad_gaunt_deathB3);
	QCPP_CALL(568855, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_gaunt.qc:365
void ad_gaunt_deathB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathB3, 2);
	// void() ad_gaunt_deathB3 = [ $deathB3, ad_gaunt_deathB4 ] {ad_monster_check_gib();
	QCPP_STATE(103.0f, G->ad_gaunt_deathB4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_gaunt.qc:367
void ad_gaunt_deathB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathB4, 2);
	// void() ad_gaunt_deathB4 = [ $deathB4, ad_gaunt_deathB5 ] {};
	QCPP_STATE(104.0f, G->ad_gaunt_deathB5);
}

// ad/ad_mon_gaunt.qc:368
void ad_gaunt_deathB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathB5, 2);
	// void() ad_gaunt_deathB5 = [ $deathB5, ad_gaunt_deathB6 ] {};
	QCPP_STATE(105.0f, G->ad_gaunt_deathB6);
}

// ad/ad_mon_gaunt.qc:369
void ad_gaunt_deathB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathB6, 2);
	// void() ad_gaunt_deathB6 = [ $deathB6, ad_gaunt_deathB7 ] {};
	QCPP_STATE(106.0f, G->ad_gaunt_deathB7);
}

// ad/ad_mon_gaunt.qc:370
void ad_gaunt_deathB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathB7, 2);
	// void() ad_gaunt_deathB7 = [ $deathB7, ad_gaunt_deathB8 ] {ad_monster_death_postcheck();};
	QCPP_STATE(107.0f, G->ad_gaunt_deathB8);
	QCPP_CALL(568869, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_gaunt.qc:371
void ad_gaunt_deathB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_deathB8, 2);
	// void() ad_gaunt_deathB8 = [ $deathB8, ad_gaunt_deathB8 ] {ad_monster_deadbody_check();};
	QCPP_STATE(108.0f, G->ad_gaunt_deathB8);
	QCPP_CALL(568872, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_gaunt.qc:375
void ad_gaunt_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_die, 4);
	float t0;
	glm::vec3 v0;
	// if (self.spawnflags & ad_MON_GAUNT_PERCH) self.ad_gibondeath = ad_TRUE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		game::self ().set (&qfields::ad_gibondeath, G->TRUE_);
	}
	// sound (self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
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
				// else self.lip = ad_PARTICLE_BURST_BLUE;
			}
			else
			{
				game::self ().set (&qfields::lip, G->FL_CLIENT_);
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
				// else self.lip = ad_EXPLODE_PLASMA_BIG;
			}
			else
			{
				game::self ().set (&qfields::lip, G->IID_HORN_OF_CONJURING_);
				// ad_SpawnExplosion(self.lip, self.oldorigin, ad_SOUND_REXP3);
			}
			qc::ad_SpawnExplosion(E(G->self)->lip, E(G->self)->oldorigin, G->ad_SOUND_REXP3);
		}
		// ad_gaunt_remove_attachment();
		qc::ad_gaunt_remove_attachment();
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_death_sound.bits ()), 1.0f, G->TRUE_);
		// self.flags = ad_FL_MONSTER;    // reset all flag conditions
		game::self ().set (&qfields::flags, G->FL_MONSTER_);
		// self.movetype = ad_MOVETYPE_TOSS;   // Affected by gravity
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_x, 568959, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_y, 568964, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random();
		QSETF(G->self, fld::velocity_z, 568969, 100.0f + t0);
		// if (random() < 0.5) ad_gaunt_deathA1();
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_gaunt_deathA1();
			// };
			return;
		}
		// else ad_gaunt_deathB1();
		qc::ad_gaunt_deathB1();
	}
	// };
}

// ad/ad_mon_gaunt.qc:423
void ad_monster_gaunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_gaunt, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_gaunt.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69191, "progs/mon_gaunt.mdl")));
	// self.ad_headmdl = "progs/h_gaunt.mdl";
	self.set (&qfields::ad_headmdl, game::Str (QSTR(69192, "progs/h_gaunt.mdl")));
	// self.ad_weaponglow = "progs/mon_gaunt_elec.mdl";
	self.set (&qfields::ad_weaponglow, game::Str (QSTR(69193, "progs/mon_gaunt_elec.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (self.ad_weaponglow);  // Lightning effect (2 colour)
	QBUILTIN(qb::precache_model, self->ad_weaponglow.bits ());
	// precache_model (ad_MODEL_PROJ_GAPLASMA); // Plasma spike/bolt
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GAPLASMA);
	// self.ad_idle_sound = "gaunt/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69194, "gaunt/idle1.wav")));
	// self.ad_idle_sound2 = "gaunt/idle3.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69195, "gaunt/idle3.wav")));
	// self.ad_idle_soundcom = "gaunt/idle2.wav";
	self.set (&qfields::ad_idle_soundcom, game::Str (QSTR(69196, "gaunt/idle2.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom.bits ());
	// precache_sound ("gaunt/wings1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69188, "gaunt/wings1.wav"));
	// precache_sound ("gaunt/plasma_start.wav");
	QBUILTIN(qb::precache_sound, QSTR(69189, "gaunt/plasma_start.wav"));
	// precache_sound ("gaunt/plasma_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69190, "gaunt/plasma_fire.wav"));
	// self.ad_pain_sound = "gaunt/pain.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69197, "gaunt/pain.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// self.ad_death_sound = "gaunt/death.wav";
	self.set (&qfields::ad_death_sound, game::Str (QSTR(69198, "gaunt/death.wav")));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// self.ad_sight_sound = "gaunt/sight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69199, "gaunt/sight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GAPLASMAGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GAPLASMAGRN);
	}
	// if (self.ad_classtype != ad_CT_CACHEGAUNT) ad_setup_gaunt();
	if (self->ad_classtype != G->ad_CT_CACHEGAUNT)
	{
		qc::ad_setup_gaunt();
	}
	// };
}

// ad/ad_mon_gaunt.qc:467
void ad_monster_judgeminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_judgeminion, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_CACHEGAUNT;
	self.set (&qfields::ad_classtype, G->ad_CT_CACHEGAUNT);
	// self.ad_poisonous = ad_TRUE; // Cache poison stuff (just in case)
	self.set (&qfields::ad_poisonous, G->TRUE_);
	// ad_monster_gaunt();
	qc::ad_monster_gaunt();
	// };
}

// ad/ad_mon_gaunt.qc:475
void ad_setup_gaunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_gaunt, 7);
	const Ent self = game::self ();
	// self.solid = ad_SOLID_NOT;    // No interaction with world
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
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	}
	// self.ad_attack_offset = '8 0 -4';  // Plasma start location
	self.set (&qfields::ad_attack_offset, glm::vec3(8.0f, 0.0f, -4.0f));
	// self.ad_deathstring = " was blasted by a Gaunt\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69200, " was blasted by a Gaunt\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_GauntCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_GauntCheckAttack);
	// self.ad_th_pain = ad_gaunt_pain;
	self.set (&qfields::ad_th_pain, G->ad_gaunt_pain);
	// self.ad_th_die = ad_gaunt_die;
	self.set (&qfields::ad_th_die, G->ad_gaunt_die);
	// if (self.spawnflags & ad_MON_GAUNT_PERCH) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_gaunt_perch1;
		self.set (&qfields::ad_th_walk, G->ad_gaunt_perch1);
		self.set (&qfields::ad_th_stand, G->ad_gaunt_perch1);
		// self.ad_th_run = self.ad_th_missile = ad_gaunt_wakeup;
		self.set (&qfields::ad_th_missile, G->ad_gaunt_wakeup);
		self.set (&qfields::ad_th_run, G->ad_gaunt_wakeup);
		// else if (self.ad_classtype == ad_CT_MINIONGAUNT) {
	}
	else if (self->ad_classtype == G->ad_CT_MINIONGAUNT)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_gaunt_minwake;
		self.set (&qfields::ad_th_walk, G->ad_gaunt_minwake);
		self.set (&qfields::ad_th_stand, G->ad_gaunt_minwake);
		// self.ad_th_run = self.ad_th_missile = ad_gaunt_minwake;
		self.set (&qfields::ad_th_missile, G->ad_gaunt_minwake);
		self.set (&qfields::ad_th_run, G->ad_gaunt_minwake);
		// else {
		// self.ad_th_stand = ad_gaunt_idle1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_gaunt_idle1);
		// self.ad_th_walk = ad_gaunt_walk1;
		self.set (&qfields::ad_th_walk, G->ad_gaunt_walk1);
		// self.ad_th_run = ad_gaunt_run1;
		self.set (&qfields::ad_th_run, G->ad_gaunt_run1);
		// self.ad_th_missile = ad_gaunt_fire1;
		self.set (&qfields::ad_th_missile, G->ad_gaunt_fire1);
		// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONGAUNT;
	}
	if (!QI(self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONGAUNT);
	}
	// if (!self.ad_classgroup) self.ad_classgroup = ad_CG_WIZARD;
	if (!QI(self->ad_classgroup))
	{
		self.set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	}
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_gaunt.qc:527
void ad_minion_gaunt (glm::vec3 ad_minion_org, int ad_minion_targ, float ad_minion_sflag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_gaunt, 2);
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
	// ad_minion.classname = "monster_gaunt";  // For function searching
	Ent (ad_minion).set (&qfields::classname, game::Str (QSTR(57097, "monster_gaunt")));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self;     // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, G->self);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONGAUNT;  // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONGAUNT);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, Ent (ad_minion_targ));
	// ad_minion.spawnflags = ad_minion_sflag;  // Spawnflags
	Ent (ad_minion).set (&qfields::spawnflags, ad_minion_sflag);
	// ad_minion.ad_classgroup = ad_CG_DCAPTAIN;  // Don't turn on master
	Ent (ad_minion).set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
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
	// ad_minion.mdl = "progs/mon_gaunt.mdl";
	Ent (ad_minion).set (&qfields::mdl, game::Str (QSTR(69191, "progs/mon_gaunt.mdl")));
	// ad_minion.ad_headmdl = "progs/h_gaunt.mdl";
	Ent (ad_minion).set (&qfields::ad_headmdl, game::Str (QSTR(69192, "progs/h_gaunt.mdl")));
	// ad_minion.ad_weaponglow = "progs/mon_gaunt_elec.mdl";
	Ent (ad_minion).set (&qfields::ad_weaponglow, game::Str (QSTR(69193, "progs/mon_gaunt_elec.mdl")));
	// ad_minion.ad_idle_sound = "gaunt/idle1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound, game::Str (QSTR(69194, "gaunt/idle1.wav")));
	// ad_minion.ad_idle_sound2 = "gaunt/idle2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound2, game::Str (QSTR(69196, "gaunt/idle2.wav")));
	// ad_minion.ad_idle_soundcom = "gaunt/idle2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_soundcom, game::Str (QSTR(69196, "gaunt/idle2.wav")));
	// ad_minion.ad_sight_sound = "gaunt/sight.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, game::Str (QSTR(69199, "gaunt/sight.wav")));
	// ad_minion.ad_pain_sound = "gaunt/pain.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, game::Str (QSTR(69197, "gaunt/pain.wav")));
	// ad_minion.ad_death_sound = "gaunt/death.wav";
	Ent (ad_minion).set (&qfields::ad_death_sound, game::Str (QSTR(69198, "gaunt/death.wav")));
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_gaunt;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_gaunt);
	// };
}

// ad/ad_mon_gaunt.qc:572
void ad_monster_polyp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_polyp, 3);
	const Ent self = game::self ();
	// if (self.health <= 0) self.health = 200;
	if (self->health <= 0.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	// self.ad_poisonous = ad_TRUE;   // Green elec/projectile
	self.set (&qfields::ad_poisonous, G->TRUE_);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// ad_monster_gaunt();
	qc::ad_monster_gaunt();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_gauntwings ()
{
	float *const qg = qcvm->globals;
	qc::ad_gauntwings ();
	QCPP_DONEG();
}
void ad_gaunt_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_create_attachment ();
	QCPP_DONEG();
}
void ad_gaunt_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_finish_attachment ();
	QCPP_DONEG();
}
void ad_gaunt_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_remove_attachment ();
	QCPP_DONEG();
}
void ad_gaunt_update_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_update_attachment (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_gaunt_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle1 ();
	QCPP_DONEG();
}
void ad_gaunt_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle2 ();
	QCPP_DONEG();
}
void ad_gaunt_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle3 ();
	QCPP_DONEG();
}
void ad_gaunt_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle4 ();
	QCPP_DONEG();
}
void ad_gaunt_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle5 ();
	QCPP_DONEG();
}
void ad_gaunt_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle6 ();
	QCPP_DONEG();
}
void ad_gaunt_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle7 ();
	QCPP_DONEG();
}
void ad_gaunt_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle8 ();
	QCPP_DONEG();
}
void ad_gaunt_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle9 ();
	QCPP_DONEG();
}
void ad_gaunt_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle10 ();
	QCPP_DONEG();
}
void ad_gaunt_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle11 ();
	QCPP_DONEG();
}
void ad_gaunt_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle12 ();
	QCPP_DONEG();
}
void ad_gaunt_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle13 ();
	QCPP_DONEG();
}
void ad_gaunt_idle14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle14 ();
	QCPP_DONEG();
}
void ad_gaunt_idle15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle15 ();
	QCPP_DONEG();
}
void ad_gaunt_idle16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle16 ();
	QCPP_DONEG();
}
void ad_gaunt_idle17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle17 ();
	QCPP_DONEG();
}
void ad_gaunt_idle18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle18 ();
	QCPP_DONEG();
}
void ad_gaunt_idle19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle19 ();
	QCPP_DONEG();
}
void ad_gaunt_idle20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle20 ();
	QCPP_DONEG();
}
void ad_gaunt_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk1 ();
	QCPP_DONEG();
}
void ad_gaunt_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk2 ();
	QCPP_DONEG();
}
void ad_gaunt_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk3 ();
	QCPP_DONEG();
}
void ad_gaunt_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk4 ();
	QCPP_DONEG();
}
void ad_gaunt_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk5 ();
	QCPP_DONEG();
}
void ad_gaunt_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk6 ();
	QCPP_DONEG();
}
void ad_gaunt_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk7 ();
	QCPP_DONEG();
}
void ad_gaunt_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk8 ();
	QCPP_DONEG();
}
void ad_gaunt_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk9 ();
	QCPP_DONEG();
}
void ad_gaunt_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk10 ();
	QCPP_DONEG();
}
void ad_gaunt_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk11 ();
	QCPP_DONEG();
}
void ad_gaunt_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk12 ();
	QCPP_DONEG();
}
void ad_gaunt_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk13 ();
	QCPP_DONEG();
}
void ad_gaunt_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk14 ();
	QCPP_DONEG();
}
void ad_gaunt_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk15 ();
	QCPP_DONEG();
}
void ad_gaunt_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk16 ();
	QCPP_DONEG();
}
void ad_gaunt_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk17 ();
	QCPP_DONEG();
}
void ad_gaunt_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk18 ();
	QCPP_DONEG();
}
void ad_gaunt_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk19 ();
	QCPP_DONEG();
}
void ad_gaunt_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk20 ();
	QCPP_DONEG();
}
void ad_gaunt_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run1 ();
	QCPP_DONEG();
}
void ad_gaunt_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run2 ();
	QCPP_DONEG();
}
void ad_gaunt_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run3 ();
	QCPP_DONEG();
}
void ad_gaunt_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run4 ();
	QCPP_DONEG();
}
void ad_gaunt_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run5 ();
	QCPP_DONEG();
}
void ad_gaunt_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run6 ();
	QCPP_DONEG();
}
void ad_gaunt_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run7 ();
	QCPP_DONEG();
}
void ad_gaunt_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run8 ();
	QCPP_DONEG();
}
void ad_gaunt_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run9 ();
	QCPP_DONEG();
}
void ad_gaunt_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run10 ();
	QCPP_DONEG();
}
void ad_gaunt_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run11 ();
	QCPP_DONEG();
}
void ad_gaunt_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run12 ();
	QCPP_DONEG();
}
void ad_gaunt_run13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run13 ();
	QCPP_DONEG();
}
void ad_gaunt_run14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run14 ();
	QCPP_DONEG();
}
void ad_gaunt_run15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run15 ();
	QCPP_DONEG();
}
void ad_gaunt_run16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run16 ();
	QCPP_DONEG();
}
void ad_gaunt_run17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run17 ();
	QCPP_DONEG();
}
void ad_gaunt_run18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run18 ();
	QCPP_DONEG();
}
void ad_gaunt_run19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run19 ();
	QCPP_DONEG();
}
void ad_gaunt_run20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run20 ();
	QCPP_DONEG();
}
void ad_gaunt_plasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_plasma ();
	QCPP_DONEG();
}
void ad_gaunt_fire1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire1 ();
	QCPP_DONEG();
}
void ad_gaunt_fire2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire2 ();
	QCPP_DONEG();
}
void ad_gaunt_fire3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire3 ();
	QCPP_DONEG();
}
void ad_gaunt_fire4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire4 ();
	QCPP_DONEG();
}
void ad_gaunt_fire5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire5 ();
	QCPP_DONEG();
}
void ad_gaunt_fire6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire6 ();
	QCPP_DONEG();
}
void ad_gaunt_fire7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire7 ();
	QCPP_DONEG();
}
void ad_gaunt_fire8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire8 ();
	QCPP_DONEG();
}
void ad_gaunt_fire9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire9 ();
	QCPP_DONEG();
}
void ad_gaunt_fire10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire10 ();
	QCPP_DONEG();
}
void ad_gaunt_fire11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire11 ();
	QCPP_DONEG();
}
void ad_gaunt_fire12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire12 ();
	QCPP_DONEG();
}
void ad_gaunt_fire13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire13 ();
	QCPP_DONEG();
}
void ad_gaunt_fire14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire14 ();
	QCPP_DONEG();
}
void ad_gaunt_fire15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire15 ();
	QCPP_DONEG();
}
void ad_gaunt_fire16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire16 ();
	QCPP_DONEG();
}
void ad_gaunt_fire17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire17 ();
	QCPP_DONEG();
}
void ad_gaunt_fire18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire18 ();
	QCPP_DONEG();
}
void ad_gaunt_fire19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire19 ();
	QCPP_DONEG();
}
void ad_gaunt_fire20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire20 ();
	QCPP_DONEG();
}
void ad_gaunt_perch1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch1 ();
	QCPP_DONEG();
}
void ad_gaunt_perch2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch2 ();
	QCPP_DONEG();
}
void ad_gaunt_perch3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch3 ();
	QCPP_DONEG();
}
void ad_gaunt_perch4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch4 ();
	QCPP_DONEG();
}
void ad_gaunt_perch5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch5 ();
	QCPP_DONEG();
}
void ad_gaunt_perch6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch6 ();
	QCPP_DONEG();
}
void ad_gaunt_perch7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch7 ();
	QCPP_DONEG();
}
void ad_gaunt_perch8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch8 ();
	QCPP_DONEG();
}
void ad_gaunt_perch9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch9 ();
	QCPP_DONEG();
}
void ad_gaunt_perch10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch10 ();
	QCPP_DONEG();
}
void ad_gaunt_perch11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch11 ();
	QCPP_DONEG();
}
void ad_gaunt_perch12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch12 ();
	QCPP_DONEG();
}
void ad_gaunt_perch13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch13 ();
	QCPP_DONEG();
}
void ad_gaunt_perch14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch14 ();
	QCPP_DONEG();
}
void ad_gaunt_perch15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch15 ();
	QCPP_DONEG();
}
void ad_gaunt_perch16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch16 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup1 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup2 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup3 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup4 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup5 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup6 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup7 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup8 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup ();
	QCPP_DONEG();
}
void ad_gaunt_minwake ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_minwake ();
	QCPP_DONEG();
}
void ad_gaunt_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA1 ();
	QCPP_DONEG();
}
void ad_gaunt_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA2 ();
	QCPP_DONEG();
}
void ad_gaunt_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA3 ();
	QCPP_DONEG();
}
void ad_gaunt_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA4 ();
	QCPP_DONEG();
}
void ad_gaunt_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA5 ();
	QCPP_DONEG();
}
void ad_gaunt_painA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA6 ();
	QCPP_DONEG();
}
void ad_gaunt_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB1 ();
	QCPP_DONEG();
}
void ad_gaunt_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB2 ();
	QCPP_DONEG();
}
void ad_gaunt_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB3 ();
	QCPP_DONEG();
}
void ad_gaunt_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB4 ();
	QCPP_DONEG();
}
void ad_gaunt_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB5 ();
	QCPP_DONEG();
}
void ad_gaunt_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_gaunt_deathA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA1 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA2 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA3 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA4 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA5 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA6 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA7 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA8 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB1 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB2 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB3 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB4 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB5 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB6 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB7 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB8 ();
	QCPP_DONEG();
}
void ad_gaunt_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_die ();
	QCPP_DONEG();
}
void ad_monster_gaunt ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_gaunt ();
	QCPP_DONEG();
}
void ad_monster_judgeminion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_judgeminion ();
	QCPP_DONEG();
}
void ad_setup_gaunt ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_gaunt ();
	QCPP_DONEG();
}
void ad_minion_gaunt ()
{
	float *const qg = qcvm->globals;
	qc::ad_minion_gaunt (QV(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_monster_polyp ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_polyp ();
	QCPP_DONEG();
}
} // namespace qct
