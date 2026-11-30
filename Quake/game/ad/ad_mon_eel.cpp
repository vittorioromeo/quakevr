// ad_mon_eel.cpp -- the game code of QuakeC's ad/ad_mon_eel.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int skin = 31;
constexpr int nextthink = 46;
constexpr int ad_walkframe = 3033;
constexpr int frame = 30;
constexpr int state = 529;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int velocity_z = 18;
constexpr int flags = 76;
constexpr int gravity = 2784;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int max_health = 79;
constexpr int ad_gib_ofs = 3778;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_blockudeath = 3820;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int ad_liquidblock = 3397;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_th_missile = 3026;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int pointcontents = 36;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_eel.qc:18
void ad_eel_swim ()
{
	QCPP_ENTERF(15281, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.skin = 0;  // Reset skin if come from combat
	QSETF(G->self, fld::skin, 564607, 0.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 564610, G->time + 0.100000001f);
	// if (self.ad_walkframe == 1) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 1.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 564618, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 5) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 5.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 564623, 0.0f);
	}
	// self.frame = $eswim1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 564626, E(G->self)->ad_walkframe);
	// if (self.state == ad_EEL_STAND) ad_ai_stand();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_ai_stand();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_EEL_WALK) ad_ai_walk(6);
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		qc::ad_ai_walk(6.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_run(10);
	qc::ad_ai_run(10.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:37
void ad_eel_stand ()
{
	QCPP_ENTERF(15282, 6);
	// void() ad_eel_stand = [ $eswim1, ad_eel_swim ] {
	QCPP_STATE(0.0f, G->ad_eel_swim);
	// self.ad_walkframe = 0; self.state = ad_EEL_STAND; ad_eel_swim();};
	QSETF(G->self, fld::ad_walkframe, 564643, 0.0f);
	QSETF(G->self, fld::state, 564645, G->TRUE_);
	qc::ad_eel_swim();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:39
void ad_eel_walk ()
{
	QCPP_ENTERF(15283, 6);
	// void() ad_eel_walk = [ $eswim1, ad_eel_swim ] {
	QCPP_STATE(0.0f, G->ad_eel_swim);
	// self.ad_walkframe = 0; self.state = ad_EEL_WALK; ad_eel_swim();};
	QSETF(G->self, fld::ad_walkframe, 564650, 0.0f);
	QSETF(G->self, fld::state, 564652, G->VR_ATT_DAGGER_);
	qc::ad_eel_swim();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:41
void ad_eel_run ()
{
	QCPP_ENTERF(15284, 6);
	// void() ad_eel_run = [ $eswim1, ad_eel_swim ] {
	QCPP_STATE(0.0f, G->ad_eel_swim);
	// self.ad_walkframe = 0; self.state = ad_EEL_RUN; ad_eel_swim();};
	QSETF(G->self, fld::ad_walkframe, 564657, 0.0f);
	QSETF(G->self, fld::state, 564659, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	qc::ad_eel_swim();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:48
void ad_eel_plasma ()
{
	QCPP_ENTERF(15285, 3);
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_eel_plasma, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_eel_plasma, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) return;
	t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f)) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 564678, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_EELBOLT + (ad_skill * ad_SPEED_EELSKILL);
	QSETF(G->self, fld::ad_attack_speed, 564682, G->VR_GRENSHOT_KNOCK_MIN_ + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_dir = normalize(self.enemy.origin - self.origin);
	ad_dir = qbi::normalize(E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONEEL, self.ad_attack_speed);
	qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_MONEEL, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:67
void ad_eel_attack1 ()
{
	QCPP_ENTERF(15286, 4);
	// void() ad_eel_attack1 = [ $eswim1, ad_eel_attack2 ] {self.skin = 1;ad_ai_face();
	QCPP_STATE(0.0f, G->ad_eel_attack2);
	QSETF(G->self, fld::skin, 564703, 1.0f);
	qc::ad_ai_face();
	// sound (self, ad_CHAN_VOICE, "eel/attack1.wav", 1, ad_ATTN_NORM);};
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69015, "eel/attack1.wav"), 1.0f, G->TRUE_);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:69
void ad_eel_attack2 ()
{
	QCPP_ENTERF(15287, 4);
	// void() ad_eel_attack2 = [ $eswim2, ad_eel_attack3 ] {self.skin = 2;ad_ai_face();
	QCPP_STATE(1.0f, G->ad_eel_attack3);
	QSETF(G->self, fld::skin, 564714, 2.0f);
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;};
	QSETF(G->self, fld::effects, 564719, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:71
void ad_eel_attack3 ()
{
	QCPP_ENTERF(15288, 4);
	// void() ad_eel_attack3 = [ $eswim3, ad_eel_attack4 ] {self.skin = 3;ad_ai_face();};
	QCPP_STATE(2.0f, G->ad_eel_attack4);
	QSETF(G->self, fld::skin, 564723, 3.0f);
	qc::ad_ai_face();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:72
void ad_eel_attack4 ()
{
	QCPP_ENTERF(15289, 4);
	// void() ad_eel_attack4 = [ $eswim4, ad_eel_attack5 ] {self.skin = 4;ad_ai_face();
	QCPP_STATE(3.0f, G->ad_eel_attack5);
	QSETF(G->self, fld::skin, 564728, 4.0f);
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;};
	QSETF(G->self, fld::effects, 564733, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:74
void ad_eel_attack5 ()
{
	QCPP_ENTERF(15290, 4);
	// void() ad_eel_attack5 = [ $eswim5, ad_eel_attack6 ] {self.skin = 5;ad_ai_face();};
	QCPP_STATE(4.0f, G->ad_eel_attack6);
	QSETF(G->self, fld::skin, 564737, 5.0f);
	qc::ad_ai_face();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:75
void ad_eel_attack6 ()
{
	QCPP_ENTERF(15291, 4);
	// void() ad_eel_attack6 = [ $eswim6, ad_eel_attack7 ] {
	QCPP_STATE(5.0f, G->ad_eel_attack7);
	// self.skin = 4; ad_ai_face(); ad_eel_plasma();};
	QSETF(G->self, fld::skin, 564742, 4.0f);
	qc::ad_ai_face();
	qc::ad_eel_plasma();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:77
void ad_eel_attack7 ()
{
	QCPP_ENTERF(15292, 4);
	// void() ad_eel_attack7 = [ $eswim1, ad_eel_attack8 ] {self.skin = 5;};
	QCPP_STATE(0.0f, G->ad_eel_attack8);
	QSETF(G->self, fld::skin, 564748, 5.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:78
void ad_eel_attack8 ()
{
	QCPP_ENTERF(15293, 4);
	// void() ad_eel_attack8 = [ $eswim2, ad_eel_attack9 ] {self.skin = 4;};
	QCPP_STATE(1.0f, G->ad_eel_attack9);
	QSETF(G->self, fld::skin, 564752, 4.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:79
void ad_eel_attack9 ()
{
	QCPP_ENTERF(15294, 4);
	// void() ad_eel_attack9 = [ $eswim3, ad_eel_attack10 ] {self.skin = 3;};
	QCPP_STATE(2.0f, G->ad_eel_attack10);
	QSETF(G->self, fld::skin, 564756, 3.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:80
void ad_eel_attack10 ()
{
	QCPP_ENTERF(15295, 4);
	// void() ad_eel_attack10 = [ $eswim4, ad_eel_attack11 ] {self.skin = 2;};
	QCPP_STATE(3.0f, G->ad_eel_attack11);
	QSETF(G->self, fld::skin, 564760, 2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:81
void ad_eel_attack11 ()
{
	QCPP_ENTERF(15296, 4);
	// void() ad_eel_attack11 = [ $eswim5, ad_eel_attack12 ] {self.skin = 1;ad_ai_face();};
	QCPP_STATE(4.0f, G->ad_eel_attack12);
	QSETF(G->self, fld::skin, 564764, 1.0f);
	qc::ad_ai_face();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:82
void ad_eel_attack12 ()
{
	QCPP_ENTERF(15297, 4);
	// void() ad_eel_attack12 = [ $eswim6, ad_eel_run ] {self.skin = 0;ad_ai_face();};
	QCPP_STATE(5.0f, G->ad_eel_run);
	QSETF(G->self, fld::skin, 564769, 0.0f);
	qc::ad_ai_face();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:87
void ad_eel_pain1 ()
{
	QCPP_ENTERF(15298, 2);
	// void() ad_eel_pain1 = [ $edeath1, ad_eel_pain2] {};
	QCPP_STATE(6.0f, G->ad_eel_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:88
void ad_eel_pain2 ()
{
	QCPP_ENTERF(15299, 2);
	// void() ad_eel_pain2 = [ $edeath2, ad_eel_pain3] {};
	QCPP_STATE(7.0f, G->ad_eel_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:89
void ad_eel_pain3 ()
{
	QCPP_ENTERF(15300, 2);
	// void() ad_eel_pain3 = [ $edeath3, ad_eel_pain4] {};
	QCPP_STATE(8.0f, G->ad_eel_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:90
void ad_eel_pain4 ()
{
	QCPP_ENTERF(15301, 2);
	// void() ad_eel_pain4 = [ $edeath4, ad_eel_pain5] {};
	QCPP_STATE(9.0f, G->ad_eel_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:91
void ad_eel_pain5 ()
{
	QCPP_ENTERF(15302, 2);
	// void() ad_eel_pain5 = [ $edeath3, ad_eel_pain6] {};
	QCPP_STATE(8.0f, G->ad_eel_pain6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:92
void ad_eel_pain6 ()
{
	QCPP_ENTERF(15303, 2);
	// void() ad_eel_pain6 = [ $edeath2, ad_eel_pain7] {};
	QCPP_STATE(7.0f, G->ad_eel_pain7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:93
void ad_eel_pain7 ()
{
	QCPP_ENTERF(15304, 2);
	// void() ad_eel_pain7 = [ $edeath1, ad_eel_run] {};
	QCPP_STATE(6.0f, G->ad_eel_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:97
void ad_eel_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(15305, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.skin = 0;
	QSETF(G->self, fld::skin, 564787, 0.0f);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) ad_eel_pain1();
		t0 = QI(E(G->self)->ad_pain_check == 1.0f);
		if (!t0)
		{
			t1 = E(G->self)->ad_pain_check == 2.0f;
		}
		if (QF(t0) || t1)
		{
			qc::ad_eel_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:112
void ad_eel_die1 ()
{
	QCPP_ENTERF(15306, 2);
	// void() ad_eel_die1 = [ $edeath1, ad_eel_die2 ] {};
	QCPP_STATE(6.0f, G->ad_eel_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:113
void ad_eel_die2 ()
{
	QCPP_ENTERF(15307, 2);
	// void() ad_eel_die2 = [ $edeath2, ad_eel_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(7.0f, G->ad_eel_die3);
	QCPP_CALL(564813, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:114
void ad_eel_die3 ()
{
	QCPP_ENTERF(15308, 2);
	// void() ad_eel_die3 = [ $edeath3, ad_eel_die4 ] {ad_monster_check_gib();self.solid = ad_SOLID_NOT;};
	QCPP_STATE(8.0f, G->ad_eel_die4);
	qc::ad_monster_check_gib();
	QSETF(G->self, fld::solid, 564817, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:115
void ad_eel_die4 ()
{
	QCPP_ENTERF(15309, 4);
	int t0;
	// void() ad_eel_die4 = [ $edeath4, ad_eel_die5 ] {
	QCPP_STATE(9.0f, G->ad_eel_die5);
	// self.movetype = ad_MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 564821, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity_z = 10 + random()*10;
	t0 = QI(qbi::random() * 10.0f);
	QSETF(G->self, fld::velocity_z, 564826, 10.0f + QF(t0));
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	QSETF(G->self, fld::flags, 564832, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:121
void ad_eel_die5 ()
{
	QCPP_ENTERF(15310, 2);
	// void() ad_eel_die5 = [ $edeath5, ad_eel_die6 ] {};
	QCPP_STATE(10.0f, G->ad_eel_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:122
void ad_eel_die6 ()
{
	QCPP_ENTERF(15311, 2);
	// void() ad_eel_die6 = [ $edeath6, ad_eel_die7 ] {};
	QCPP_STATE(11.0f, G->ad_eel_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:123
void ad_eel_die7 ()
{
	QCPP_ENTERF(15312, 2);
	// void() ad_eel_die7 = [ $edeath7, ad_eel_die8 ] {};
	QCPP_STATE(12.0f, G->ad_eel_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:124
void ad_eel_die8 ()
{
	QCPP_ENTERF(15313, 2);
	// void() ad_eel_die8 = [ $edeath8, ad_eel_die9 ] {};
	QCPP_STATE(13.0f, G->ad_eel_die9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:125
void ad_eel_die9 ()
{
	QCPP_ENTERF(15314, 2);
	// void() ad_eel_die9 = [ $edeath9, ad_eel_die10 ] {};
	QCPP_STATE(14.0f, G->ad_eel_die10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:126
void ad_eel_die10 ()
{
	QCPP_ENTERF(15315, 2);
	// void() ad_eel_die10 = [ $edeath10, ad_eel_die11 ] {};
	QCPP_STATE(15.0f, G->ad_eel_die11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:127
void ad_eel_die11 ()
{
	QCPP_ENTERF(15316, 2);
	// void() ad_eel_die11 = [ $edeath11, ad_eel_die12 ] {};
	QCPP_STATE(16.0f, G->ad_eel_die12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:128
void ad_eel_die12 ()
{
	QCPP_ENTERF(15317, 2);
	// void() ad_eel_die12 = [ $edeath12, ad_eel_die13 ] {};
	QCPP_STATE(17.0f, G->ad_eel_die13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:129
void ad_eel_die13 ()
{
	QCPP_ENTERF(15318, 2);
	// void() ad_eel_die13 = [ $edeath13, ad_eel_die14 ] {};
	QCPP_STATE(18.0f, G->ad_eel_die14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:130
void ad_eel_die14 ()
{
	QCPP_ENTERF(15319, 2);
	// void() ad_eel_die14 = [ $edeath14, ad_eel_die15 ] {ad_monster_death_postcheck();};
	QCPP_STATE(19.0f, G->ad_eel_die15);
	QCPP_CALL(564854, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:131
void ad_eel_die15 ()
{
	QCPP_ENTERF(15320, 2);
	// void() ad_eel_die15 = [ $edeath15, ad_eel_die15 ] {ad_monster_deadbody_check();};
	QCPP_STATE(20.0f, G->ad_eel_die15);
	QCPP_CALL(564857, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:135
void ad_eel_die ()
{
	QCPP_ENTERF(15321, 3);
	// self.skin = 0;
	QSETF(G->self, fld::skin, 564859, 0.0f);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// if (pointcontents(self.origin) == ad_CONTENT_WATER) self.gravity = 0.25;
		QBUILTIN(qb::pointcontents, E(G->self)->origin);
		if (F(OFS_RETURN) == G->CONTENT_WATER_)
		{
			QSETF(G->self, fld::gravity, 564868, 0.25f);
		}
		// sound (self, ad_CHAN_BODY, "eel/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69016, "eel/death1.wav"), 1.0f, G->TRUE_);
		// self.ad_bbmins = '-12 -12 -1';
		QSETV3(G->self, fld::ad_bbmins, 564876, glm::vec3(-12.0f, -12.0f, -1.0f));
		// self.ad_bbmaxs = '12 12 12';
		QSETV3(G->self, fld::ad_bbmaxs, 564878, glm::vec3(12.0f, 12.0f, 12.0f));
		// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// self.max_health = ad_MON_GIBFOUNTAIN;
		QSETF(G->self, fld::max_health, 564884, G->CONTENT_WATER_);
		// self.ad_gib_ofs = '0 0 32';
		QSETV3(G->self, fld::ad_gib_ofs, 564886, glm::vec3(0.0f, 0.0f, 32.0f));
		// ad_eel_die1 ();
		qc::ad_eel_die1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_eel.qc:167
void ad_monster_eel ()
{
	QCPP_ENTERF(15322, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_eel.mdl";
	QSETI(G->self, fld::mdl, 564894, QSTR(69020, "progs/mon_eel.mdl"));
	// self.ad_headmdl = "progs/h_eel.mdl";
	QSETI(G->self, fld::ad_headmdl, 564896, QSTR(69021, "progs/h_eel.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_PLASMA);  // Plasma spike/bolt
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// self.ad_idle_sound = "eel/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 564904, QSTR(69022, "eel/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("eel/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69015, "eel/attack1.wav"));
	// precache_sound ("eel/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69016, "eel/death1.wav"));
	// self.ad_pain_sound = "eel/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 564912, QSTR(69023, "eel/pain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_sight_sound = "eel/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 564916, QSTR(69024, "eel/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 564924, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMAGRN);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 564928, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 564930, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_EEL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 564935, G->IID_PLASMA_GUN_);
	}
	// if (self.health < 1) self.health = 35;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 564940, 35.0f);
	}
	// self.ad_gibhealth = -25;
	QSETF(G->self, fld::ad_gibhealth, 564942, -25.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 564944, 0.0f);
	// self.ad_pain_flinch = 10;   // Easy response to pain
	QSETF(G->self, fld::ad_pain_flinch, 564946, 10.0f);
	// self.ad_steptype = ad_FS_FLYING;  // It has no sea legs!
	QSETF(G->self, fld::ad_steptype, 564948, G->MOVETYPE_BOUNCE_);
	// self.ad_blockudeath = ad_TRUE;  // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 564950, G->TRUE_);
	// self.ad_attack_offset = '20 0 -2'; // Plasma start location
	QSETV3(G->self, fld::ad_attack_offset, 564952, glm::vec3(20.0f, 0.0f, -2.0f));
	// self.ad_deathstring = " was electrified by an Eel\n";
	QSETI(G->self, fld::ad_deathstring, 564954, QSTR(56603, " was electrified by an Eel\n"));
	// if (self.spawnflags & ad_MON_LIQUIDBLOCK) self.ad_liquidblock = ad_TRUE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_liquidblock, 564960, G->TRUE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 564962, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 564964, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 564966, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 564968, 0.0f);
	// self.ad_th_checkattack = ad_EelCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 564970, G->ad_EelCheckAttack);
	// self.ad_th_stand = ad_eel_stand;
	QSETI(G->self, fld::ad_th_stand, 564972, G->ad_eel_stand);
	// self.ad_th_walk = ad_eel_walk;
	QSETI(G->self, fld::ad_th_walk, 564974, G->ad_eel_walk);
	// self.ad_th_run = ad_eel_run;
	QSETI(G->self, fld::ad_th_run, 564976, G->ad_eel_run);
	// self.ad_th_pain = ad_eel_pain;
	QSETI(G->self, fld::ad_th_pain, 564978, G->ad_eel_pain);
	// self.ad_th_die = ad_eel_die;
	QSETI(G->self, fld::ad_th_die, 564980, G->ad_eel_die);
	// self.ad_th_missile = ad_eel_attack1;
	QSETI(G->self, fld::ad_th_missile, 564982, G->ad_eel_attack1);
	// self.ad_classtype = ad_CT_MONEEL;
	QSETF(G->self, fld::ad_classtype, 564984, G->ad_CT_MONEEL);
	// self.ad_classgroup = ad_CG_FISH;
	QSETF(G->self, fld::ad_classgroup, 564986, G->ad_CG_FISH);
	// self.ad_classmove = ad_MON_MOVESWIM;
	QSETF(G->self, fld::ad_classmove, 564988, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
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
