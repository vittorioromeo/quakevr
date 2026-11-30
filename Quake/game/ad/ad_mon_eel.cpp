// ad_mon_eel.cpp -- the game code of QuakeC's ad/ad_mon_eel.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_eel.h"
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
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int pointcontents = 36;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_eel_swim = 15281;
constexpr int ad_eel_stand = 15282;
constexpr int ad_eel_walk = 15283;
constexpr int ad_eel_run = 15284;
constexpr int ad_eel_plasma = 15285;
constexpr int ad_eel_attack1 = 15286;
constexpr int ad_eel_attack2 = 15287;
constexpr int ad_eel_attack3 = 15288;
constexpr int ad_eel_attack4 = 15289;
constexpr int ad_eel_attack5 = 15290;
constexpr int ad_eel_attack6 = 15291;
constexpr int ad_eel_attack7 = 15292;
constexpr int ad_eel_attack8 = 15293;
constexpr int ad_eel_attack9 = 15294;
constexpr int ad_eel_attack10 = 15295;
constexpr int ad_eel_attack11 = 15296;
constexpr int ad_eel_attack12 = 15297;
constexpr int ad_eel_pain1 = 15298;
constexpr int ad_eel_pain2 = 15299;
constexpr int ad_eel_pain3 = 15300;
constexpr int ad_eel_pain4 = 15301;
constexpr int ad_eel_pain5 = 15302;
constexpr int ad_eel_pain6 = 15303;
constexpr int ad_eel_pain7 = 15304;
constexpr int ad_eel_pain = 15305;
constexpr int ad_eel_die1 = 15306;
constexpr int ad_eel_die2 = 15307;
constexpr int ad_eel_die3 = 15308;
constexpr int ad_eel_die4 = 15309;
constexpr int ad_eel_die5 = 15310;
constexpr int ad_eel_die6 = 15311;
constexpr int ad_eel_die7 = 15312;
constexpr int ad_eel_die8 = 15313;
constexpr int ad_eel_die9 = 15314;
constexpr int ad_eel_die10 = 15315;
constexpr int ad_eel_die11 = 15316;
constexpr int ad_eel_die12 = 15317;
constexpr int ad_eel_die13 = 15318;
constexpr int ad_eel_die14 = 15319;
constexpr int ad_eel_die15 = 15320;
constexpr int ad_eel_die = 15321;
constexpr int ad_monster_eel = 15322;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_eel.qc:18
void ad_eel_swim ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_swim, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// self.skin = 0;  // Reset skin if come from combat
	game::self ().set (&qfields::skin, 0.0f);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_walkframe == 1) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 1.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 5) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 5.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $eswim1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, E(G->self)->ad_walkframe);
	// if (self.state == ad_EEL_STAND) ad_ai_stand();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_ai_stand();
		// };
		return;
	}
	// else if (self.state == ad_EEL_WALK) ad_ai_walk(6);
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		qc::ad_ai_walk(6.0f);
		// };
		return;
	}
	// else ad_ai_run(10);
	qc::ad_ai_run(10.0f);
	// };
}

// ad/ad_mon_eel.qc:37
void ad_eel_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_stand, 6);
	// void() ad_eel_stand = [ $eswim1, ad_eel_swim ] {
	QCPP_STATE(0.0f, G->ad_eel_swim);
	// self.ad_walkframe = 0; self.state = ad_EEL_STAND; ad_eel_swim();};
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, G->TRUE_);
	qc::ad_eel_swim();
}

// ad/ad_mon_eel.qc:39
void ad_eel_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_walk, 6);
	// void() ad_eel_walk = [ $eswim1, ad_eel_swim ] {
	QCPP_STATE(0.0f, G->ad_eel_swim);
	// self.ad_walkframe = 0; self.state = ad_EEL_WALK; ad_eel_swim();};
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	qc::ad_eel_swim();
}

// ad/ad_mon_eel.qc:41
void ad_eel_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_run, 6);
	// void() ad_eel_run = [ $eswim1, ad_eel_swim ] {
	QCPP_STATE(0.0f, G->ad_eel_swim);
	// self.ad_walkframe = 0; self.state = ad_EEL_RUN; ad_eel_swim();};
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	qc::ad_eel_swim();
}

// ad/ad_mon_eel.qc:48
void ad_eel_plasma ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_plasma, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_eel_plasma, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_eel_plasma.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) return;
	t0 = qc::ad_visblocked_wide(QI(self->enemy.bits ()), self->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f)) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_EELBOLT + (ad_skill * ad_SPEED_EELSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_GRENSHOT_KNOCK_MIN_ + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_dir = normalize(self.enemy.origin - self.origin);
	ad_dir = qbi::normalize(E(self->enemy)->origin - self->origin);
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONEEL, self.ad_attack_speed);
	qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_MONEEL, self->ad_attack_speed);
	// };
}

// ad/ad_mon_eel.qc:67
void ad_eel_attack1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack1, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack1 = [ $eswim1, ad_eel_attack2 ] {self.skin = 1;ad_ai_face();
	QCPP_STATE(0.0f, G->ad_eel_attack2);
	self.set (&qfields::skin, 1.0f);
	qc::ad_ai_face();
	// sound (self, ad_CHAN_VOICE, "eel/attack1.wav", 1, ad_ATTN_NORM);};
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69015, "eel/attack1.wav"), 1.0f, G->TRUE_);
}

// ad/ad_mon_eel.qc:69
void ad_eel_attack2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack2, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack2 = [ $eswim2, ad_eel_attack3 ] {self.skin = 2;ad_ai_face();
	QCPP_STATE(1.0f, G->ad_eel_attack3);
	self.set (&qfields::skin, 2.0f);
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;};
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// ad/ad_mon_eel.qc:71
void ad_eel_attack3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack3, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack3 = [ $eswim3, ad_eel_attack4 ] {self.skin = 3;ad_ai_face();};
	QCPP_STATE(2.0f, G->ad_eel_attack4);
	self.set (&qfields::skin, 3.0f);
	qc::ad_ai_face();
}

// ad/ad_mon_eel.qc:72
void ad_eel_attack4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack4, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack4 = [ $eswim4, ad_eel_attack5 ] {self.skin = 4;ad_ai_face();
	QCPP_STATE(3.0f, G->ad_eel_attack5);
	self.set (&qfields::skin, 4.0f);
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;};
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// ad/ad_mon_eel.qc:74
void ad_eel_attack5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack5, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack5 = [ $eswim5, ad_eel_attack6 ] {self.skin = 5;ad_ai_face();};
	QCPP_STATE(4.0f, G->ad_eel_attack6);
	self.set (&qfields::skin, 5.0f);
	qc::ad_ai_face();
}

// ad/ad_mon_eel.qc:75
void ad_eel_attack6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack6, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack6 = [ $eswim6, ad_eel_attack7 ] {
	QCPP_STATE(5.0f, G->ad_eel_attack7);
	// self.skin = 4; ad_ai_face(); ad_eel_plasma();};
	self.set (&qfields::skin, 4.0f);
	qc::ad_ai_face();
	qc::ad_eel_plasma();
}

// ad/ad_mon_eel.qc:77
void ad_eel_attack7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack7, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack7 = [ $eswim1, ad_eel_attack8 ] {self.skin = 5;};
	QCPP_STATE(0.0f, G->ad_eel_attack8);
	self.set (&qfields::skin, 5.0f);
}

// ad/ad_mon_eel.qc:78
void ad_eel_attack8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack8, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack8 = [ $eswim2, ad_eel_attack9 ] {self.skin = 4;};
	QCPP_STATE(1.0f, G->ad_eel_attack9);
	self.set (&qfields::skin, 4.0f);
}

// ad/ad_mon_eel.qc:79
void ad_eel_attack9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack9, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack9 = [ $eswim3, ad_eel_attack10 ] {self.skin = 3;};
	QCPP_STATE(2.0f, G->ad_eel_attack10);
	self.set (&qfields::skin, 3.0f);
}

// ad/ad_mon_eel.qc:80
void ad_eel_attack10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack10, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack10 = [ $eswim4, ad_eel_attack11 ] {self.skin = 2;};
	QCPP_STATE(3.0f, G->ad_eel_attack11);
	self.set (&qfields::skin, 2.0f);
}

// ad/ad_mon_eel.qc:81
void ad_eel_attack11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack11, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack11 = [ $eswim5, ad_eel_attack12 ] {self.skin = 1;ad_ai_face();};
	QCPP_STATE(4.0f, G->ad_eel_attack12);
	self.set (&qfields::skin, 1.0f);
	qc::ad_ai_face();
}

// ad/ad_mon_eel.qc:82
void ad_eel_attack12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_attack12, 4);
	const Ent self = game::self ();
	// void() ad_eel_attack12 = [ $eswim6, ad_eel_run ] {self.skin = 0;ad_ai_face();};
	QCPP_STATE(5.0f, G->ad_eel_run);
	self.set (&qfields::skin, 0.0f);
	qc::ad_ai_face();
}

// ad/ad_mon_eel.qc:87
void ad_eel_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_pain1, 2);
	// void() ad_eel_pain1 = [ $edeath1, ad_eel_pain2] {};
	QCPP_STATE(6.0f, G->ad_eel_pain2);
}

// ad/ad_mon_eel.qc:88
void ad_eel_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_pain2, 2);
	// void() ad_eel_pain2 = [ $edeath2, ad_eel_pain3] {};
	QCPP_STATE(7.0f, G->ad_eel_pain3);
}

// ad/ad_mon_eel.qc:89
void ad_eel_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_pain3, 2);
	// void() ad_eel_pain3 = [ $edeath3, ad_eel_pain4] {};
	QCPP_STATE(8.0f, G->ad_eel_pain4);
}

// ad/ad_mon_eel.qc:90
void ad_eel_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_pain4, 2);
	// void() ad_eel_pain4 = [ $edeath4, ad_eel_pain5] {};
	QCPP_STATE(9.0f, G->ad_eel_pain5);
}

// ad/ad_mon_eel.qc:91
void ad_eel_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_pain5, 2);
	// void() ad_eel_pain5 = [ $edeath3, ad_eel_pain6] {};
	QCPP_STATE(8.0f, G->ad_eel_pain6);
}

// ad/ad_mon_eel.qc:92
void ad_eel_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_pain6, 2);
	// void() ad_eel_pain6 = [ $edeath2, ad_eel_pain7] {};
	QCPP_STATE(7.0f, G->ad_eel_pain7);
}

// ad/ad_mon_eel.qc:93
void ad_eel_pain7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_pain7, 2);
	// void() ad_eel_pain7 = [ $edeath1, ad_eel_run] {};
	QCPP_STATE(6.0f, G->ad_eel_run);
}

// ad/ad_mon_eel.qc:97
void ad_eel_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_pain, 5);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.skin = 0;
	self.set (&qfields::skin, 0.0f);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) ad_eel_pain1();
		t0 = QI(self->ad_pain_check == 1.0f);
		if (!t0)
		{
			t1 = self->ad_pain_check == 2.0f;
		}
		if (QF(t0) || t1)
		{
			qc::ad_eel_pain1();
		}
		// };
	}
}

// ad/ad_mon_eel.qc:112
void ad_eel_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die1, 2);
	// void() ad_eel_die1 = [ $edeath1, ad_eel_die2 ] {};
	QCPP_STATE(6.0f, G->ad_eel_die2);
}

// ad/ad_mon_eel.qc:113
void ad_eel_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die2, 2);
	// void() ad_eel_die2 = [ $edeath2, ad_eel_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(7.0f, G->ad_eel_die3);
	QCPP_CALL(564813, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_eel.qc:114
void ad_eel_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die3, 2);
	// void() ad_eel_die3 = [ $edeath3, ad_eel_die4 ] {ad_monster_check_gib();self.solid = ad_SOLID_NOT;};
	QCPP_STATE(8.0f, G->ad_eel_die4);
	qc::ad_monster_check_gib();
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_eel.qc:115
void ad_eel_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die4, 4);
	const Ent self = game::self ();
	int t0;
	// void() ad_eel_die4 = [ $edeath4, ad_eel_die5 ] {
	QCPP_STATE(9.0f, G->ad_eel_die5);
	// self.movetype = ad_MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity_z = 10 + random()*10;
	t0 = QI(qbi::random() * 10.0f);
	QSETF(G->self, fld::velocity_z, 564826, 10.0f + QF(t0));
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF(t0));
	// };
}

// ad/ad_mon_eel.qc:121
void ad_eel_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die5, 2);
	// void() ad_eel_die5 = [ $edeath5, ad_eel_die6 ] {};
	QCPP_STATE(10.0f, G->ad_eel_die6);
}

// ad/ad_mon_eel.qc:122
void ad_eel_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die6, 2);
	// void() ad_eel_die6 = [ $edeath6, ad_eel_die7 ] {};
	QCPP_STATE(11.0f, G->ad_eel_die7);
}

// ad/ad_mon_eel.qc:123
void ad_eel_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die7, 2);
	// void() ad_eel_die7 = [ $edeath7, ad_eel_die8 ] {};
	QCPP_STATE(12.0f, G->ad_eel_die8);
}

// ad/ad_mon_eel.qc:124
void ad_eel_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die8, 2);
	// void() ad_eel_die8 = [ $edeath8, ad_eel_die9 ] {};
	QCPP_STATE(13.0f, G->ad_eel_die9);
}

// ad/ad_mon_eel.qc:125
void ad_eel_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die9, 2);
	// void() ad_eel_die9 = [ $edeath9, ad_eel_die10 ] {};
	QCPP_STATE(14.0f, G->ad_eel_die10);
}

// ad/ad_mon_eel.qc:126
void ad_eel_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die10, 2);
	// void() ad_eel_die10 = [ $edeath10, ad_eel_die11 ] {};
	QCPP_STATE(15.0f, G->ad_eel_die11);
}

// ad/ad_mon_eel.qc:127
void ad_eel_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die11, 2);
	// void() ad_eel_die11 = [ $edeath11, ad_eel_die12 ] {};
	QCPP_STATE(16.0f, G->ad_eel_die12);
}

// ad/ad_mon_eel.qc:128
void ad_eel_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die12, 2);
	// void() ad_eel_die12 = [ $edeath12, ad_eel_die13 ] {};
	QCPP_STATE(17.0f, G->ad_eel_die13);
}

// ad/ad_mon_eel.qc:129
void ad_eel_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die13, 2);
	// void() ad_eel_die13 = [ $edeath13, ad_eel_die14 ] {};
	QCPP_STATE(18.0f, G->ad_eel_die14);
}

// ad/ad_mon_eel.qc:130
void ad_eel_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die14, 2);
	// void() ad_eel_die14 = [ $edeath14, ad_eel_die15 ] {ad_monster_death_postcheck();};
	QCPP_STATE(19.0f, G->ad_eel_die15);
	QCPP_CALL(564854, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_eel.qc:131
void ad_eel_die15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die15, 2);
	// void() ad_eel_die15 = [ $edeath15, ad_eel_die15 ] {ad_monster_deadbody_check();};
	QCPP_STATE(20.0f, G->ad_eel_die15);
	QCPP_CALL(564857, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_eel.qc:135
void ad_eel_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eel_die, 3);
	// self.skin = 0;
	game::self ().set (&qfields::skin, 0.0f);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// if (pointcontents(self.origin) == ad_CONTENT_WATER) self.gravity = 0.25;
		QBUILTIN(qb::pointcontents, E(G->self)->origin);
		if (F(OFS_RETURN) == G->CONTENT_WATER_)
		{
			game::self ().set (&qfields::gravity, 0.25f);
		}
		// sound (self, ad_CHAN_BODY, "eel/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69016, "eel/death1.wav"), 1.0f, G->TRUE_);
		// self.ad_bbmins = '-12 -12 -1';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-12.0f, -12.0f, -1.0f));
		// self.ad_bbmaxs = '12 12 12';
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(12.0f, 12.0f, 12.0f));
		// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// self.max_health = ad_MON_GIBFOUNTAIN;
		game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
		// self.ad_gib_ofs = '0 0 32';
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3(0.0f, 0.0f, 32.0f));
		// ad_eel_die1 ();
		qc::ad_eel_die1();
	}
	// };
}

// ad/ad_mon_eel.qc:167
void ad_monster_eel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_eel, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_eel.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69020, "progs/mon_eel.mdl")));
	// self.ad_headmdl = "progs/h_eel.mdl";
	self.set (&qfields::ad_headmdl, game::Str (QSTR(69021, "progs/h_eel.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_PLASMA);  // Plasma spike/bolt
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// self.ad_idle_sound = "eel/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69022, "eel/idle1.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound ("eel/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69015, "eel/attack1.wav"));
	// precache_sound ("eel/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69016, "eel/death1.wav"));
	// self.ad_pain_sound = "eel/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69023, "eel/pain1.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// self.ad_sight_sound = "eel/sight1.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69024, "eel/sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMAGRN);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_EEL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->IID_PLASMA_GUN_);
	}
	// if (self.health < 1) self.health = 35;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 35.0f);
	}
	// self.ad_gibhealth = -25;
	self.set (&qfields::ad_gibhealth, -25.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;   // Easy response to pain
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_FLYING;  // It has no sea legs!
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_blockudeath = ad_TRUE;  // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_attack_offset = '20 0 -2'; // Plasma start location
	self.set (&qfields::ad_attack_offset, glm::vec3(20.0f, 0.0f, -2.0f));
	// self.ad_deathstring = " was electrified by an Eel\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(56603, " was electrified by an Eel\n")));
	// if (self.spawnflags & ad_MON_LIQUIDBLOCK) self.ad_liquidblock = ad_TRUE;
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::ad_liquidblock, G->TRUE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_EelCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_EelCheckAttack);
	// self.ad_th_stand = ad_eel_stand;
	self.set (&qfields::ad_th_stand, G->ad_eel_stand);
	// self.ad_th_walk = ad_eel_walk;
	self.set (&qfields::ad_th_walk, G->ad_eel_walk);
	// self.ad_th_run = ad_eel_run;
	self.set (&qfields::ad_th_run, G->ad_eel_run);
	// self.ad_th_pain = ad_eel_pain;
	self.set (&qfields::ad_th_pain, G->ad_eel_pain);
	// self.ad_th_die = ad_eel_die;
	self.set (&qfields::ad_th_die, G->ad_eel_die);
	// self.ad_th_missile = ad_eel_attack1;
	self.set (&qfields::ad_th_missile, G->ad_eel_attack1);
	// self.ad_classtype = ad_CT_MONEEL;
	self.set (&qfields::ad_classtype, G->ad_CT_MONEEL);
	// self.ad_classgroup = ad_CG_FISH;
	self.set (&qfields::ad_classgroup, G->ad_CG_FISH);
	// self.ad_classmove = ad_MON_MOVESWIM;
	self.set (&qfields::ad_classmove, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_eel_swim ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_swim ();
	QCPP_DONEG();
}
void ad_eel_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_stand ();
	QCPP_DONEG();
}
void ad_eel_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_walk ();
	QCPP_DONEG();
}
void ad_eel_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_run ();
	QCPP_DONEG();
}
void ad_eel_plasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_plasma ();
	QCPP_DONEG();
}
void ad_eel_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack1 ();
	QCPP_DONEG();
}
void ad_eel_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack2 ();
	QCPP_DONEG();
}
void ad_eel_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack3 ();
	QCPP_DONEG();
}
void ad_eel_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack4 ();
	QCPP_DONEG();
}
void ad_eel_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack5 ();
	QCPP_DONEG();
}
void ad_eel_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack6 ();
	QCPP_DONEG();
}
void ad_eel_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack7 ();
	QCPP_DONEG();
}
void ad_eel_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack8 ();
	QCPP_DONEG();
}
void ad_eel_attack9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack9 ();
	QCPP_DONEG();
}
void ad_eel_attack10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack10 ();
	QCPP_DONEG();
}
void ad_eel_attack11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack11 ();
	QCPP_DONEG();
}
void ad_eel_attack12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_attack12 ();
	QCPP_DONEG();
}
void ad_eel_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_pain1 ();
	QCPP_DONEG();
}
void ad_eel_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_pain2 ();
	QCPP_DONEG();
}
void ad_eel_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_pain3 ();
	QCPP_DONEG();
}
void ad_eel_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_pain4 ();
	QCPP_DONEG();
}
void ad_eel_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_pain5 ();
	QCPP_DONEG();
}
void ad_eel_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_pain6 ();
	QCPP_DONEG();
}
void ad_eel_pain7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_pain7 ();
	QCPP_DONEG();
}
void ad_eel_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_eel_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die1 ();
	QCPP_DONEG();
}
void ad_eel_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die2 ();
	QCPP_DONEG();
}
void ad_eel_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die3 ();
	QCPP_DONEG();
}
void ad_eel_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die4 ();
	QCPP_DONEG();
}
void ad_eel_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die5 ();
	QCPP_DONEG();
}
void ad_eel_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die6 ();
	QCPP_DONEG();
}
void ad_eel_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die7 ();
	QCPP_DONEG();
}
void ad_eel_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die8 ();
	QCPP_DONEG();
}
void ad_eel_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die9 ();
	QCPP_DONEG();
}
void ad_eel_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die10 ();
	QCPP_DONEG();
}
void ad_eel_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die11 ();
	QCPP_DONEG();
}
void ad_eel_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die12 ();
	QCPP_DONEG();
}
void ad_eel_die13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die13 ();
	QCPP_DONEG();
}
void ad_eel_die14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die14 ();
	QCPP_DONEG();
}
void ad_eel_die15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die15 ();
	QCPP_DONEG();
}
void ad_eel_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_eel_die ();
	QCPP_DONEG();
}
void ad_monster_eel ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_eel ();
	QCPP_DONEG();
}
} // namespace qct
