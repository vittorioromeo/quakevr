// rogue_mummy.cpp -- the game code of QuakeC's rogue_mummy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_mummy.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/orig_mon_zombie.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/rogue_mummy.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int mummy_stand1 = 7724;
constexpr int mummy_stand2 = 7725;
constexpr int mummy_stand3 = 7726;
constexpr int mummy_stand4 = 7727;
constexpr int mummy_stand5 = 7728;
constexpr int mummy_stand6 = 7729;
constexpr int mummy_stand7 = 7730;
constexpr int mummy_stand8 = 7731;
constexpr int mummy_stand9 = 7732;
constexpr int mummy_stand10 = 7733;
constexpr int mummy_stand11 = 7734;
constexpr int mummy_stand12 = 7735;
constexpr int mummy_stand13 = 7736;
constexpr int mummy_stand14 = 7737;
constexpr int mummy_stand15 = 7738;
constexpr int mummy_walk1 = 7739;
constexpr int mummy_walk2 = 7740;
constexpr int mummy_walk3 = 7741;
constexpr int mummy_walk4 = 7742;
constexpr int mummy_walk5 = 7743;
constexpr int mummy_walk6 = 7744;
constexpr int mummy_walk7 = 7745;
constexpr int mummy_walk8 = 7746;
constexpr int mummy_walk9 = 7747;
constexpr int mummy_walk10 = 7748;
constexpr int mummy_walk11 = 7749;
constexpr int mummy_walk12 = 7750;
constexpr int mummy_walk13 = 7751;
constexpr int mummy_walk14 = 7752;
constexpr int mummy_walk15 = 7753;
constexpr int mummy_walk16 = 7754;
constexpr int mummy_walk17 = 7755;
constexpr int mummy_walk18 = 7756;
constexpr int mummy_walk19 = 7757;
constexpr int mummy_run1 = 7758;
constexpr int mummy_run2 = 7759;
constexpr int mummy_run3 = 7760;
constexpr int mummy_run4 = 7761;
constexpr int mummy_run5 = 7762;
constexpr int mummy_run6 = 7763;
constexpr int mummy_run7 = 7764;
constexpr int mummy_run8 = 7765;
constexpr int mummy_run9 = 7766;
constexpr int mummy_run10 = 7767;
constexpr int mummy_run11 = 7768;
constexpr int mummy_run12 = 7769;
constexpr int mummy_run13 = 7770;
constexpr int mummy_run14 = 7771;
constexpr int mummy_run15 = 7772;
constexpr int mummy_run16 = 7773;
constexpr int mummy_run17 = 7774;
constexpr int mummy_run18 = 7775;
constexpr int mummyGrenadeTouch = 7776;
constexpr int mummyFireGrenade = 7777;
constexpr int mummy_atta1 = 7778;
constexpr int mummy_atta2 = 7779;
constexpr int mummy_atta3 = 7780;
constexpr int mummy_atta4 = 7781;
constexpr int mummy_atta5 = 7782;
constexpr int mummy_atta6 = 7783;
constexpr int mummy_atta7 = 7784;
constexpr int mummy_atta8 = 7785;
constexpr int mummy_atta9 = 7786;
constexpr int mummy_atta10 = 7787;
constexpr int mummy_atta11 = 7788;
constexpr int mummy_atta12 = 7789;
constexpr int mummy_atta13 = 7790;
constexpr int mummy_attb1 = 7791;
constexpr int mummy_attb2 = 7792;
constexpr int mummy_attb3 = 7793;
constexpr int mummy_attb4 = 7794;
constexpr int mummy_attb5 = 7795;
constexpr int mummy_attb6 = 7796;
constexpr int mummy_attb7 = 7797;
constexpr int mummy_attb8 = 7798;
constexpr int mummy_attb9 = 7799;
constexpr int mummy_attb10 = 7800;
constexpr int mummy_attb11 = 7801;
constexpr int mummy_attb12 = 7802;
constexpr int mummy_attb13 = 7803;
constexpr int mummy_attb14 = 7804;
constexpr int mummy_attc1 = 7805;
constexpr int mummy_attc2 = 7806;
constexpr int mummy_attc3 = 7807;
constexpr int mummy_attc4 = 7808;
constexpr int mummy_attc5 = 7809;
constexpr int mummy_attc6 = 7810;
constexpr int mummy_attc7 = 7811;
constexpr int mummy_attc8 = 7812;
constexpr int mummy_attc9 = 7813;
constexpr int mummy_attc10 = 7814;
constexpr int mummy_attc11 = 7815;
constexpr int mummy_attc12 = 7816;
constexpr int mummy_missile = 7817;
constexpr int mummy_paina1 = 7818;
constexpr int mummy_paina2 = 7819;
constexpr int mummy_paina3 = 7820;
constexpr int mummy_paina4 = 7821;
constexpr int mummy_paina5 = 7822;
constexpr int mummy_paina6 = 7823;
constexpr int mummy_paina7 = 7824;
constexpr int mummy_paina8 = 7825;
constexpr int mummy_paina9 = 7826;
constexpr int mummy_paina10 = 7827;
constexpr int mummy_paina11 = 7828;
constexpr int mummy_paina12 = 7829;
constexpr int mummy_painb1 = 7830;
constexpr int mummy_painb2 = 7831;
constexpr int mummy_painb3 = 7832;
constexpr int mummy_painb4 = 7833;
constexpr int mummy_painb5 = 7834;
constexpr int mummy_painb6 = 7835;
constexpr int mummy_painb7 = 7836;
constexpr int mummy_painb8 = 7837;
constexpr int mummy_painb9 = 7838;
constexpr int mummy_painb10 = 7839;
constexpr int mummy_painb11 = 7840;
constexpr int mummy_painb12 = 7841;
constexpr int mummy_painb13 = 7842;
constexpr int mummy_painb14 = 7843;
constexpr int mummy_painb15 = 7844;
constexpr int mummy_painb16 = 7845;
constexpr int mummy_painb17 = 7846;
constexpr int mummy_painb18 = 7847;
constexpr int mummy_painb19 = 7848;
constexpr int mummy_painb20 = 7849;
constexpr int mummy_painb21 = 7850;
constexpr int mummy_painb22 = 7851;
constexpr int mummy_painb23 = 7852;
constexpr int mummy_painb24 = 7853;
constexpr int mummy_painb25 = 7854;
constexpr int mummy_painb26 = 7855;
constexpr int mummy_painb27 = 7856;
constexpr int mummy_painb28 = 7857;
constexpr int mummy_painc1 = 7858;
constexpr int mummy_painc2 = 7859;
constexpr int mummy_painc3 = 7860;
constexpr int mummy_painc4 = 7861;
constexpr int mummy_painc5 = 7862;
constexpr int mummy_painc6 = 7863;
constexpr int mummy_painc7 = 7864;
constexpr int mummy_painc8 = 7865;
constexpr int mummy_painc9 = 7866;
constexpr int mummy_painc10 = 7867;
constexpr int mummy_painc11 = 7868;
constexpr int mummy_painc12 = 7869;
constexpr int mummy_painc13 = 7870;
constexpr int mummy_painc14 = 7871;
constexpr int mummy_painc15 = 7872;
constexpr int mummy_painc16 = 7873;
constexpr int mummy_painc17 = 7874;
constexpr int mummy_painc18 = 7875;
constexpr int mummy_paind1 = 7876;
constexpr int mummy_paind2 = 7877;
constexpr int mummy_paind3 = 7878;
constexpr int mummy_paind4 = 7879;
constexpr int mummy_paind5 = 7880;
constexpr int mummy_paind6 = 7881;
constexpr int mummy_paind7 = 7882;
constexpr int mummy_paind8 = 7883;
constexpr int mummy_paind9 = 7884;
constexpr int mummy_paind10 = 7885;
constexpr int mummy_paind11 = 7886;
constexpr int mummy_paind12 = 7887;
constexpr int mummy_paind13 = 7888;
constexpr int mummy_paine1 = 7889;
constexpr int mummy_paine2 = 7890;
constexpr int mummy_paine3 = 7891;
constexpr int mummy_paine4 = 7892;
constexpr int mummy_paine5 = 7893;
constexpr int mummy_paine6 = 7894;
constexpr int mummy_paine7 = 7895;
constexpr int mummy_paine8 = 7896;
constexpr int mummy_paine9 = 7897;
constexpr int mummy_paine10 = 7898;
constexpr int mummy_paine11 = 7899;
constexpr int mummy_paine12 = 7900;
constexpr int mummy_paine13 = 7901;
constexpr int mummy_paine14 = 7902;
constexpr int mummy_paine15 = 7903;
constexpr int mummy_paine16 = 7904;
constexpr int mummy_paine17 = 7905;
constexpr int mummy_paine18 = 7906;
constexpr int mummy_paine19 = 7907;
constexpr int mummy_paine20 = 7908;
constexpr int mummy_paine21 = 7909;
constexpr int mummy_paine22 = 7910;
constexpr int mummy_paine23 = 7911;
constexpr int mummy_paine24 = 7912;
constexpr int mummy_paine25 = 7913;
constexpr int mummy_paine26 = 7914;
constexpr int mummy_paine27 = 7915;
constexpr int mummy_paine28 = 7916;
constexpr int mummy_paine29 = 7917;
constexpr int mummy_paine30 = 7918;
constexpr int mummy_die = 7919;
constexpr int mummy_pain = 7920;
constexpr int mummy_sleep = 7921;
constexpr int mummy_wake = 7922;
constexpr int monster_mummy = 7923;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_mummy_mdl {56453}; // "progs/mummy.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_zombie_idle_w2_wav {62426}; // "sound/zombie/idle_w2.wav"
constexpr game::StrImm sound_zombie_z_fall_wav {62427}; // "sound/zombie/z_fall.wav"
constexpr game::StrImm sound_zombie_z_gib_wav {62428}; // "sound/zombie/z_gib.wav"
constexpr game::StrImm sound_zombie_z_hit_wav {62429}; // "sound/zombie/z_hit.wav"
constexpr game::StrImm sound_zombie_z_idle1_wav {62431}; // "sound/zombie/z_idle1.wav"
constexpr game::StrImm sound_zombie_z_idle_wav {62430}; // "sound/zombie/z_idle.wav"
constexpr game::StrImm sound_zombie_z_miss_wav {62432}; // "sound/zombie/z_miss.wav"
constexpr game::StrImm sound_zombie_z_pain1_wav {62434}; // "sound/zombie/z_pain1.wav"
constexpr game::StrImm sound_zombie_z_pain_wav {62433}; // "sound/zombie/z_pain.wav"
constexpr game::StrImm sound_zombie_z_shot1_wav {62435}; // "sound/zombie/z_shot1.wav"
constexpr game::StrImm zombie_idle_w2_wav {55624}; // "zombie/idle_w2.wav"
constexpr game::StrImm zombie_z_fall_wav {55622}; // "zombie/z_fall.wav"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
constexpr game::StrImm zombie_z_idle1_wav {55617}; // "zombie/z_idle1.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
constexpr game::StrImm zombie_z_pain1_wav {55621}; // "zombie/z_pain1.wav"
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
constexpr game::StrImm zombie_z_shot1_wav {55618}; // "zombie/z_shot1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_mummy.qc:90
static void mummy_walk19_act (Ent)
{
	QCPP_VM ();
	// void() mummy_walk19    =[  $walk19,    mummy_walk1    ]
	bool t0;
	// ai_walk(0);
	qc::ai_walk (0.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// rogue_mummy.qc:114
static void mummy_run18_act (Ent)
{
	QCPP_VM ();
	// void() mummy_run18     =[  $run18,     mummy_run1 ]
	bool t0;
	// ai_run(16);
	qc::ai_run (16.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// if(random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// rogue_mummy.qc:132
void mummyGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummyGrenadeTouch);
	float mummyDamage;
	int t0;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;     // don't explode on owner
		return;
	}
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// mummyDamage = 15 + random() * 15;
		t0 = QI (qbi::random () * 15.0f);
		mummyDamage = 15.0f + QF (t0);
		// VR_Proj_Begin(QVR_PROJ_BOLT, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->TRUE_, 0.0f);
		// T_Damage(other, self, self.owner, mummyDamage);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), mummyDamage);
		// sound(self, CHAN_WEAPON, "zombie/z_hit.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::zombie_z_hit_wav, 1.0f, G->TRUE_);
		// VR_Proj_End();
		qc::VR_Proj_End ();
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// sound(self, CHAN_WEAPON, "zombie/z_miss.wav", 1, ATTN_NORM);   // bounce sound
	qc::sound (G->self, G->TRUE_, qstr::zombie_z_miss_wav, 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Remove;
	game::self ().set (&qfields::touch, G->SUB_Remove);
	// };
}

// rogue_mummy.qc:160
void mummyFireGrenade (Ent self, glm::vec3 st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummyFireGrenade);
	int missile, t0;
	glm::vec3 org, v0;
	// sound(self, CHAN_WEAPON, "zombie/z_shot1.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::zombie_z_shot1_wav, 1.0f, G->TRUE_);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// org = self.origin + st_x * v_forward + st_y * v_right + (st_z - 24) * v_up;
	v0 = self->origin + (st.x * G->v_forward);
	v0 = v0 + (st.y * G->v_right);
	org = v0 + ((st.z - 24.0f) * G->v_up);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// if(!VR_AI_ShotReady(org)) { remove(missile); return; }
	t0 = QI (qc::VR_AI_ShotReady (self, org));
	if (!t0)
	{
		bi::remove (Ent (missile));
		return;
	}
	// missile.velocity = normalize(VR_AI_Origin(self.enemy) - org);
	Ent (missile).set (&qfields::velocity, qbi::normalize (qc::VR_AI_Origin (self, self->enemy) - org));
	// missile.velocity = missile.velocity * 600;
	Ent (missile).set (&qfields::velocity, E (missile)->velocity * 600.0f);
	// missile.velocity_z = 200;
	QSETF (missile, fld::velocity_z, 386314, 200.0f);
	// missile.velocity = VR_AimCone_Bend(missile.velocity, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	Ent (missile).set (&qfields::velocity, qc::VR_AimCone_Bend (self, E (missile)->velocity, G->VR_ATT_DAGGER_));
	// missile.avelocity = '3000 1000 2000';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (3000.0f, 1000.0f, 2000.0f));
	// missile.touch = mummyGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->mummyGrenadeTouch);
	// missile.nextthink = time + 2.5;
	Ent (missile).set (&qfields::nextthink, G->time + 2.5f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/zom_gib.mdl");
	bi::setmodel (Ent (missile), qstr::progs_zom_gib_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, org);
	bi::setorigin (Ent (missile), org);
	// };
}

// rogue_mummy.qc:245
void mummy_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_missile);
	float r;
	// r = random();
	r = qbi::random ();
	// if(r < 0.3)
	if (r < 0.300000012f)
	{
		// mummy_atta1();
		game::playFrame (G->mummy_atta1);
		// };
		return;
	}
	// else if(r < 0.6)
	if (r < 0.600000024f)
	{
		// mummy_attb1();
		game::playFrame (G->mummy_attb1);
		// };
		return;
	}
	// mummy_attc1();
	game::playFrame (G->mummy_attc1);
	// };
}

// rogue_mummy.qc:357
static void mummy_paine10_act (Ent self)
{
	QCPP_VM ();
	// void() mummy_paine10   =[  $paine10,   mummy_paine11  ]
	// sound(self, CHAN_BODY, "zombie/z_fall.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
	// zombie_lie(); // QVR: lying in reach of shots (orig_mon_zombie.qc; stock: not solid)
	qc::zombie_lie (self);
	// };
}

// rogue_mummy.qc:364
static void mummy_paine12_act (Ent self)
{
	QCPP_VM ();
	// void() mummy_paine12   =[  $paine12,   mummy_paine13  ]
	int t0;
	// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(!walkmove(0, 0))
	t0 = QI (bi::walkmove (0.0f, 0.0f));
	if (!t0)
	{
		// self.think = mummy_paine11;
		self.set (&qfields::think, G->mummy_paine11);
		// zombie_lie(); // QVR: waiting for room, solid (stock: not solid, out of reach for good if it never fit)
		qc::zombie_lie (self);
		// return;
		return;
	}
	// };
}

// rogue_mummy.qc:398
void mummy_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_die);
	// self.health = -35;
	self.set (&qfields::health, -35.0f);
	// sound(self, CHAN_VOICE, "zombie/z_gib.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_gib_wav, 1.0f, G->TRUE_);
	// ThrowHead ("progs/h_zombie.mdl", self.health);
	qc::ThrowHead (self, qstr::progs_h_zombie_mdl, self->health);
	// ThrowGib("progs/gib1.mdl", self.health);
	qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
	// ThrowGib("progs/gib2.mdl", self.health);
	qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
	// ThrowGib("progs/gib3.mdl", self.health);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
	// };
}

// rogue_mummy.qc:413
void mummy_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_pain);
	float r;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// r = random();
	r = qbi::random ();
	// if(r > 0.24)
	if (r > 0.239999995f)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 2.5;
	self.set (&qfields::pain_finished, G->time + 2.5f);
	// if(r < 0.06)
	if (r < 0.0599999987f)
	{
		// mummy_paina1();
		game::playFrame (G->mummy_paina1, self);
		// };
		return;
	}
	// else if(r <  0.12)
	if (r < 0.119999997f)
	{
		// mummy_painb1();
		game::playFrame (G->mummy_painb1, self);
		// };
		return;
	}
	// else if(r <  0.18)
	if (r < 0.180000007f)
	{
		// mummy_painc1();
		game::playFrame (G->mummy_painc1, self);
		// };
		return;
	}
	// mummy_paind1();
	game::playFrame (G->mummy_paind1, self);
	// };
}

// rogue_mummy.qc:438
void mummy_wake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_wake);
	// self.th_stand = mummy_stand1;
	self.set (&qfields::th_stand, G->mummy_stand1);
	// self.th_walk = mummy_walk1;
	self.set (&qfields::th_walk, G->mummy_walk1);
	// self.th_pain = mummy_pain;
	self.set (&qfields::th_pain, G->mummy_pain);
	// self.th_run = mummy_run1;
	self.set (&qfields::th_run, G->mummy_run1);
	// self.th_missile = mummy_missile;
	self.set (&qfields::th_missile, G->mummy_missile);
	// mummy_paine12();
	game::playFrame (G->mummy_paine12, self);
	// };
}

/*QUAKED monster_mummy (1 0 0) (-16 -16 -24) (16 16 32) Ambush Lying Stronger

Lying - mummy will start lying down, and stand when player spotted.
Stronger - mummy starts with 1000 hitpoints, rather than 500.
*/
// rogue_mummy.qc:458
void monster_mummy (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_mummy);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/mummy.mdl", "sound/zombie/idle_w2.wav", "sound/zombie/z_fall.wav", "sound/zombie/z_gib.wav") && VR_Has4("sound/zombie/z_
	t0 = qc::VR_Has4 (qstr::progs_mummy_mdl,
	                  qstr::sound_zombie_idle_w2_wav,
	                  qstr::sound_zombie_z_fall_wav,
	                  qstr::sound_zombie_z_gib_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_zombie_z_hit_wav,
		                              qstr::sound_zombie_z_idle_wav,
		                              qstr::sound_zombie_z_idle1_wav,
		                              qstr::sound_zombie_z_miss_wav);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_zombie_z_pain_wav,
		                              qstr::sound_zombie_z_pain1_wav,
		                              qstr::sound_zombie_z_shot1_wav,
		                              qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_mummy, $paine12, mummy_paine13); // VR: knocked down (vr_knockdown.qc): lying: paine13 on rises
	qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_mummy, 173.0f, G->mummy_paine13);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/mummy.mdl");
	bi::precache_model (qstr::progs_mummy_mdl);
	// precache_model("progs/h_zombie.mdl");
	bi::precache_model (qstr::progs_h_zombie_mdl);
	// precache_model("progs/zom_gib.mdl");
	bi::precache_model (qstr::progs_zom_gib_mdl);
	// precache_sound("zombie/z_idle.wav");
	bi::precache_sound (qstr::zombie_z_idle_wav);
	// precache_sound("zombie/z_idle1.wav");
	bi::precache_sound (qstr::zombie_z_idle1_wav);
	// precache_sound("zombie/z_shot1.wav");
	bi::precache_sound (qstr::zombie_z_shot1_wav);
	// precache_sound("zombie/z_gib.wav");
	bi::precache_sound (qstr::zombie_z_gib_wav);
	// precache_sound("zombie/z_pain.wav");
	bi::precache_sound (qstr::zombie_z_pain_wav);
	// precache_sound("zombie/z_pain1.wav");
	bi::precache_sound (qstr::zombie_z_pain1_wav);
	// precache_sound("zombie/z_fall.wav");
	bi::precache_sound (qstr::zombie_z_fall_wav);
	// precache_sound("zombie/z_miss.wav");
	bi::precache_sound (qstr::zombie_z_miss_wav);
	// precache_sound("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// precache_sound("zombie/idle_w2.wav");
	bi::precache_sound (qstr::zombie_idle_w2_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/mummy.mdl");
	bi::setmodel (self, qstr::progs_mummy_mdl);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// if(self.spawnflags & MUMMY_STRONG)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = 1000;
		self.set (&qfields::health, 1000.0f);
		// else
		// self.health = 500;
	}
	else
	{
		self.set (&qfields::health, 500.0f);
		// self.th_stand = mummy_stand1;
	}
	self.set (&qfields::th_stand, G->mummy_stand1);
	// self.th_walk = mummy_walk1;
	self.set (&qfields::th_walk, G->mummy_walk1);
	// self.th_run = mummy_run1;
	self.set (&qfields::th_run, G->mummy_run1);
	// self.th_pain = mummy_pain;
	self.set (&qfields::th_pain, G->mummy_pain);
	// self.th_die = mummy_die;
	self.set (&qfields::th_die, G->mummy_die);
	// self.th_missile = mummy_missile;
	self.set (&qfields::th_missile, G->mummy_missile);
	// if(self.spawnflags & SPAWN_LYING)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-16 -16 -24', '16 16 -16');
		bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, -16.0f));
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// self.th_stand = mummy_sleep;
		self.set (&qfields::th_stand, G->mummy_sleep);
		// self.th_run = mummy_wake;
		self.set (&qfields::th_run, G->mummy_wake);
		// self.th_walk = mummy_wake;
		self.set (&qfields::th_walk, G->mummy_wake);
		// self.th_pain = asPainFn(mummy_wake);
		self.set (&qfields::th_pain, game::Fn (qc::asPainFn (G->mummy_wake.num ())));
		// self.th_missile = mummy_wake;
		self.set (&qfields::th_missile, G->mummy_wake);
		// walkmonster_start();
		qc::walkmonster_start (self);
		// };
		return;
	}
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_mummy[] = {
	// rogue_mummy.qc:56
	{fnum::mummy_stand1, 0, fnum::mummy_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::mummy_stand2, 1, fnum::mummy_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::mummy_stand3, 2, fnum::mummy_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::mummy_stand4, 3, fnum::mummy_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::mummy_stand5, 4, fnum::mummy_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::mummy_stand6, 5, fnum::mummy_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::mummy_stand7, 6, fnum::mummy_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::mummy_stand8, 7, fnum::mummy_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::mummy_stand9, 8, fnum::mummy_stand10, [] (Ent) { qc::ai_stand (); }}, // $stand9
	{fnum::mummy_stand10, 9, fnum::mummy_stand11, [] (Ent) { qc::ai_stand (); }}, // $stand10
	{fnum::mummy_stand11, 10, fnum::mummy_stand12, [] (Ent) { qc::ai_stand (); }}, // $stand11
	{fnum::mummy_stand12, 11, fnum::mummy_stand13, [] (Ent) { qc::ai_stand (); }}, // $stand12
	{fnum::mummy_stand13, 12, fnum::mummy_stand14, [] (Ent) { qc::ai_stand (); }}, // $stand13
	{fnum::mummy_stand14, 13, fnum::mummy_stand15, [] (Ent) { qc::ai_stand (); }}, // $stand14
	{fnum::mummy_stand15, 14, fnum::mummy_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand15

	// rogue_mummy.qc:72
	{fnum::mummy_walk1, 15, fnum::mummy_walk2, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk1
	{fnum::mummy_walk2, 16, fnum::mummy_walk3, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk2
	{fnum::mummy_walk3, 17, fnum::mummy_walk4, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk3
	{fnum::mummy_walk4, 18, fnum::mummy_walk5, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk4
	{fnum::mummy_walk5, 19, fnum::mummy_walk6, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk5
	{fnum::mummy_walk6, 20, fnum::mummy_walk7, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk6
	{fnum::mummy_walk7, 21, fnum::mummy_walk8, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk7
	{fnum::mummy_walk8, 22, fnum::mummy_walk9, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk8
	{fnum::mummy_walk9, 23, fnum::mummy_walk10, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk9
	{fnum::mummy_walk10, 24, fnum::mummy_walk11, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk10
	{fnum::mummy_walk11, 25, fnum::mummy_walk12, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk11
	{fnum::mummy_walk12, 26, fnum::mummy_walk13, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk12
	{fnum::mummy_walk13, 27, fnum::mummy_walk14, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk13
	{fnum::mummy_walk14, 28, fnum::mummy_walk15, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk14
	{fnum::mummy_walk15, 29, fnum::mummy_walk16, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk15
	{fnum::mummy_walk16, 30, fnum::mummy_walk17, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk16
	{fnum::mummy_walk17, 31, fnum::mummy_walk18, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk17
	{fnum::mummy_walk18, 32, fnum::mummy_walk19, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk18
	{fnum::mummy_walk19, 33, fnum::mummy_walk1, mummy_walk19_act}, // $walk19

	// rogue_mummy.qc:97
	{fnum::mummy_run1, 34, fnum::mummy_run2, [] (Ent) { qc::ai_run (2.0f); game::self ().set (&qfields::inpain, 0.0f); }}, // $run1
	{fnum::mummy_run2, 35, fnum::mummy_run3, [] (Ent) { qc::ai_run (2.0f); }}, // $run2
	{fnum::mummy_run3, 36, fnum::mummy_run4, [] (Ent) { qc::ai_run (0.0f); }}, // $run3
	{fnum::mummy_run4, 37, fnum::mummy_run5, [] (Ent) { qc::ai_run (2.0f); }}, // $run4
	{fnum::mummy_run5, 38, fnum::mummy_run6, [] (Ent) { qc::ai_run (4.0f); }}, // $run5
	{fnum::mummy_run6, 39, fnum::mummy_run7, [] (Ent) { qc::ai_run (6.0f); }}, // $run6
	{fnum::mummy_run7, 40, fnum::mummy_run8, [] (Ent) { qc::ai_run (8.0f); }}, // $run7
	{fnum::mummy_run8, 41, fnum::mummy_run9, [] (Ent) { qc::ai_run (8.0f); }}, // $run8
	{fnum::mummy_run9, 42, fnum::mummy_run10, [] (Ent) { qc::ai_run (4.0f); }}, // $run9
	{fnum::mummy_run10, 43, fnum::mummy_run11, [] (Ent) { qc::ai_run (0.0f); }}, // $run10
	{fnum::mummy_run11, 44, fnum::mummy_run12, [] (Ent) { qc::ai_run (0.0f); }}, // $run11
	{fnum::mummy_run12, 45, fnum::mummy_run13, [] (Ent) { qc::ai_run (0.0f); }}, // $run12
	{fnum::mummy_run13, 46, fnum::mummy_run14, [] (Ent) { qc::ai_run (4.0f); }}, // $run13
	{fnum::mummy_run14, 47, fnum::mummy_run15, [] (Ent) { qc::ai_run (8.0f); }}, // $run14
	{fnum::mummy_run15, 48, fnum::mummy_run16, [] (Ent) { qc::ai_run (12.0f); }}, // $run15
	{fnum::mummy_run16, 49, fnum::mummy_run17, [] (Ent) { qc::ai_run (14.0f); }}, // $run16
	{fnum::mummy_run17, 50, fnum::mummy_run18, [] (Ent) { qc::ai_run (6.0f); }}, // $run17
	{fnum::mummy_run18, 51, fnum::mummy_run1, mummy_run18_act}, // $run18

	// rogue_mummy.qc:199
	{fnum::mummy_atta1, 52, fnum::mummy_atta2, [] (Ent self) { qc::ai_face (self); }}, // $atta1
	{fnum::mummy_atta2, 53, fnum::mummy_atta3, [] (Ent self) { qc::ai_face (self); }}, // $atta2
	{fnum::mummy_atta3, 54, fnum::mummy_atta4, [] (Ent self) { qc::ai_face (self); }}, // $atta3
	{fnum::mummy_atta4, 55, fnum::mummy_atta5, [] (Ent self) { qc::ai_face (self); }}, // $atta4
	{fnum::mummy_atta5, 56, fnum::mummy_atta6, [] (Ent self) { qc::ai_face (self); }}, // $atta5
	{fnum::mummy_atta6, 57, fnum::mummy_atta7, [] (Ent self) { qc::ai_face (self); }}, // $atta6
	{fnum::mummy_atta7, 58, fnum::mummy_atta8, [] (Ent self) { qc::ai_face (self); }}, // $atta7
	{fnum::mummy_atta8, 59, fnum::mummy_atta9, [] (Ent self) { qc::ai_face (self); }}, // $atta8
	{fnum::mummy_atta9, 60, fnum::mummy_atta10, [] (Ent self) { qc::ai_face (self); }}, // $atta9
	{fnum::mummy_atta10, 61, fnum::mummy_atta11, [] (Ent self) { qc::ai_face (self); }}, // $atta10
	{fnum::mummy_atta11, 62, fnum::mummy_atta12, [] (Ent self) { qc::ai_face (self); }}, // $atta11
	{fnum::mummy_atta12, 63, fnum::mummy_atta13, [] (Ent self) { qc::ai_face (self); }}, // $atta12
	{fnum::mummy_atta13, 64, fnum::mummy_run1, [] (Ent self) { qc::ai_face (self); qc::mummyFireGrenade (self, glm::vec3 (-10.0f, -22.0f, 30.0f)); }}, // $atta13

	// rogue_mummy.qc:214
	{fnum::mummy_attb1, 65, fnum::mummy_attb2, [] (Ent self) { qc::ai_face (self); }}, // $attb1
	{fnum::mummy_attb2, 66, fnum::mummy_attb3, [] (Ent self) { qc::ai_face (self); }}, // $attb2
	{fnum::mummy_attb3, 67, fnum::mummy_attb4, [] (Ent self) { qc::ai_face (self); }}, // $attb3
	{fnum::mummy_attb4, 68, fnum::mummy_attb5, [] (Ent self) { qc::ai_face (self); }}, // $attb4
	{fnum::mummy_attb5, 69, fnum::mummy_attb6, [] (Ent self) { qc::ai_face (self); }}, // $attb5
	{fnum::mummy_attb6, 70, fnum::mummy_attb7, [] (Ent self) { qc::ai_face (self); }}, // $attb6
	{fnum::mummy_attb7, 71, fnum::mummy_attb8, [] (Ent self) { qc::ai_face (self); }}, // $attb7
	{fnum::mummy_attb8, 72, fnum::mummy_attb9, [] (Ent self) { qc::ai_face (self); }}, // $attb8
	{fnum::mummy_attb9, 73, fnum::mummy_attb10, [] (Ent self) { qc::ai_face (self); }}, // $attb9
	{fnum::mummy_attb10, 74, fnum::mummy_attb11, [] (Ent self) { qc::ai_face (self); }}, // $attb10
	{fnum::mummy_attb11, 75, fnum::mummy_attb12, [] (Ent self) { qc::ai_face (self); }}, // $attb11
	{fnum::mummy_attb12, 76, fnum::mummy_attb13, [] (Ent self) { qc::ai_face (self); }}, // $attb12
	{fnum::mummy_attb13, 77, fnum::mummy_attb14, [] (Ent self) { qc::ai_face (self); }}, // $attb13
	{fnum::mummy_attb14, 77, fnum::mummy_run1, [] (Ent self) { qc::ai_face (self); qc::mummyFireGrenade (self, glm::vec3 (-10.0f, -24.0f, 29.0f)); }}, // $attb13

	// rogue_mummy.qc:230
	{fnum::mummy_attc1, 79, fnum::mummy_attc2, [] (Ent self) { qc::ai_face (self); }}, // $attc1
	{fnum::mummy_attc2, 80, fnum::mummy_attc3, [] (Ent self) { qc::ai_face (self); }}, // $attc2
	{fnum::mummy_attc3, 81, fnum::mummy_attc4, [] (Ent self) { qc::ai_face (self); }}, // $attc3
	{fnum::mummy_attc4, 82, fnum::mummy_attc5, [] (Ent self) { qc::ai_face (self); }}, // $attc4
	{fnum::mummy_attc5, 83, fnum::mummy_attc6, [] (Ent self) { qc::ai_face (self); }}, // $attc5
	{fnum::mummy_attc6, 84, fnum::mummy_attc7, [] (Ent self) { qc::ai_face (self); }}, // $attc6
	{fnum::mummy_attc7, 85, fnum::mummy_attc8, [] (Ent self) { qc::ai_face (self); }}, // $attc7
	{fnum::mummy_attc8, 86, fnum::mummy_attc9, [] (Ent self) { qc::ai_face (self); }}, // $attc8
	{fnum::mummy_attc9, 87, fnum::mummy_attc10, [] (Ent self) { qc::ai_face (self); }}, // $attc9
	{fnum::mummy_attc10, 88, fnum::mummy_attc11, [] (Ent self) { qc::ai_face (self); }}, // $attc10
	{fnum::mummy_attc11, 89, fnum::mummy_attc12, [] (Ent self) { qc::ai_face (self); }}, // $attc11
	{fnum::mummy_attc12, 90, fnum::mummy_run1, [] (Ent self) { qc::ai_face (self); qc::mummyFireGrenade (self, glm::vec3 (-12.0f, -19.0f, 29.0f)); }}, // $attc12

	// rogue_mummy.qc:267
	{fnum::mummy_paina1, 91, fnum::mummy_paina2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_); }}, // $paina1
	{fnum::mummy_paina2, 92, fnum::mummy_paina3, [] (Ent self) { qc::ai_painforward (self, 3.0f); }}, // $paina2
	{fnum::mummy_paina3, 93, fnum::mummy_paina4, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $paina3
	{fnum::mummy_paina4, 94, fnum::mummy_paina5, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paina4
	{fnum::mummy_paina5, 95, fnum::mummy_paina6, [] (Ent self) { qc::ai_pain (self, 3.0f); }}, // $paina5
	{fnum::mummy_paina6, 96, fnum::mummy_paina7, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paina6
	{fnum::mummy_paina7, 97, fnum::mummy_paina8}, // $paina7
	{fnum::mummy_paina8, 98, fnum::mummy_paina9}, // $paina8
	{fnum::mummy_paina9, 99, fnum::mummy_paina10}, // $paina9
	{fnum::mummy_paina10, 100, fnum::mummy_paina11}, // $paina10
	{fnum::mummy_paina11, 101, fnum::mummy_paina12}, // $paina11
	{fnum::mummy_paina12, 102, fnum::mummy_run1}, // $paina12

	// rogue_mummy.qc:281
	{fnum::mummy_painb1, 103, fnum::mummy_painb2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain1_wav, 1.0f, G->TRUE_); }}, // $painb1
	{fnum::mummy_painb2, 104, fnum::mummy_painb3, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $painb2
	{fnum::mummy_painb3, 105, fnum::mummy_painb4, [] (Ent self) { qc::ai_pain (self, 8.0f); }}, // $painb3
	{fnum::mummy_painb4, 106, fnum::mummy_painb5, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $painb4
	{fnum::mummy_painb5, 107, fnum::mummy_painb6, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $painb5
	{fnum::mummy_painb6, 108, fnum::mummy_painb7}, // $painb6
	{fnum::mummy_painb7, 109, fnum::mummy_painb8}, // $painb7
	{fnum::mummy_painb8, 110, fnum::mummy_painb9}, // $painb8
	{fnum::mummy_painb9, 111, fnum::mummy_painb10, [] (Ent self) { QCPP_VM (); qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_); }}, // $painb9
	{fnum::mummy_painb10, 112, fnum::mummy_painb11}, // $painb10
	{fnum::mummy_painb11, 113, fnum::mummy_painb12}, // $painb11
	{fnum::mummy_painb12, 114, fnum::mummy_painb13}, // $painb12
	{fnum::mummy_painb13, 115, fnum::mummy_painb14}, // $painb13
	{fnum::mummy_painb14, 116, fnum::mummy_painb15}, // $painb14
	{fnum::mummy_painb15, 117, fnum::mummy_painb16}, // $painb15
	{fnum::mummy_painb16, 118, fnum::mummy_painb17}, // $painb16
	{fnum::mummy_painb17, 119, fnum::mummy_painb18}, // $painb17
	{fnum::mummy_painb18, 120, fnum::mummy_painb19}, // $painb18
	{fnum::mummy_painb19, 121, fnum::mummy_painb20}, // $painb19
	{fnum::mummy_painb20, 122, fnum::mummy_painb21}, // $painb20
	{fnum::mummy_painb21, 123, fnum::mummy_painb22}, // $painb21
	{fnum::mummy_painb22, 124, fnum::mummy_painb23}, // $painb22
	{fnum::mummy_painb23, 125, fnum::mummy_painb24}, // $painb23
	{fnum::mummy_painb24, 126, fnum::mummy_painb25}, // $painb24
	{fnum::mummy_painb25, 127, fnum::mummy_painb26, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $painb25
	{fnum::mummy_painb26, 128, fnum::mummy_painb27}, // $painb26
	{fnum::mummy_painb27, 129, fnum::mummy_painb28}, // $painb27
	{fnum::mummy_painb28, 130, fnum::mummy_run1}, // $painb28

	// rogue_mummy.qc:312
	{fnum::mummy_painc1, 131, fnum::mummy_painc2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain1_wav, 1.0f, G->TRUE_); }}, // $painc1
	{fnum::mummy_painc2, 132, fnum::mummy_painc3}, // $painc2
	{fnum::mummy_painc3, 133, fnum::mummy_painc4, [] (Ent self) { qc::ai_pain (self, 3.0f); }}, // $painc3
	{fnum::mummy_painc4, 134, fnum::mummy_painc5, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $painc4
	{fnum::mummy_painc5, 135, fnum::mummy_painc6}, // $painc5
	{fnum::mummy_painc6, 136, fnum::mummy_painc7}, // $painc6
	{fnum::mummy_painc7, 137, fnum::mummy_painc8}, // $painc7
	{fnum::mummy_painc8, 138, fnum::mummy_painc9}, // $painc8
	{fnum::mummy_painc9, 139, fnum::mummy_painc10}, // $painc9
	{fnum::mummy_painc10, 140, fnum::mummy_painc11}, // $painc10
	{fnum::mummy_painc11, 141, fnum::mummy_painc12, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $painc11
	{fnum::mummy_painc12, 142, fnum::mummy_painc13, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $painc12
	{fnum::mummy_painc13, 143, fnum::mummy_painc14}, // $painc13
	{fnum::mummy_painc14, 144, fnum::mummy_painc15}, // $painc14
	{fnum::mummy_painc15, 145, fnum::mummy_painc16}, // $painc15
	{fnum::mummy_painc16, 146, fnum::mummy_painc17}, // $painc16
	{fnum::mummy_painc17, 147, fnum::mummy_painc18}, // $painc17
	{fnum::mummy_painc18, 148, fnum::mummy_run1}, // $painc18

	// rogue_mummy.qc:332
	{fnum::mummy_paind1, 149, fnum::mummy_paind2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_); }}, // $paind1
	{fnum::mummy_paind2, 150, fnum::mummy_paind3}, // $paind2
	{fnum::mummy_paind3, 151, fnum::mummy_paind4}, // $paind3
	{fnum::mummy_paind4, 152, fnum::mummy_paind5}, // $paind4
	{fnum::mummy_paind5, 153, fnum::mummy_paind6}, // $paind5
	{fnum::mummy_paind6, 154, fnum::mummy_paind7}, // $paind6
	{fnum::mummy_paind7, 155, fnum::mummy_paind8}, // $paind7
	{fnum::mummy_paind8, 156, fnum::mummy_paind9}, // $paind8
	{fnum::mummy_paind9, 157, fnum::mummy_paind10, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paind9
	{fnum::mummy_paind10, 158, fnum::mummy_paind11}, // $paind10
	{fnum::mummy_paind11, 159, fnum::mummy_paind12}, // $paind11
	{fnum::mummy_paind12, 160, fnum::mummy_paind13}, // $paind12
	{fnum::mummy_paind13, 161, fnum::mummy_run1}, // $paind13

	// rogue_mummy.qc:347
	{fnum::mummy_paine1, 162, fnum::mummy_paine2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_); }}, // $paine1
	{fnum::mummy_paine2, 163, fnum::mummy_paine3, [] (Ent self) { qc::ai_pain (self, 8.0f); }}, // $paine2
	{fnum::mummy_paine3, 164, fnum::mummy_paine4, [] (Ent self) { qc::ai_pain (self, 5.0f); }}, // $paine3
	{fnum::mummy_paine4, 165, fnum::mummy_paine5, [] (Ent self) { qc::ai_pain (self, 3.0f); }}, // $paine4
	{fnum::mummy_paine5, 166, fnum::mummy_paine6, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paine5
	{fnum::mummy_paine6, 167, fnum::mummy_paine7, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $paine6
	{fnum::mummy_paine7, 168, fnum::mummy_paine8, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paine7
	{fnum::mummy_paine8, 169, fnum::mummy_paine9, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paine8
	{fnum::mummy_paine9, 170, fnum::mummy_paine10, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $paine9
	{fnum::mummy_paine10, 171, fnum::mummy_paine11, mummy_paine10_act}, // $paine10
	{fnum::mummy_paine11, 172, fnum::mummy_paine12, [] (Ent self) { self.set (&qfields::nextthink, self->nextthink + 5.0f); }}, // $paine11
	{fnum::mummy_paine12, 173, fnum::mummy_paine13, mummy_paine12_act}, // $paine12
	{fnum::mummy_paine13, 174, fnum::mummy_paine14}, // $paine13
	{fnum::mummy_paine14, 175, fnum::mummy_paine15}, // $paine14
	{fnum::mummy_paine15, 176, fnum::mummy_paine16}, // $paine15
	{fnum::mummy_paine16, 177, fnum::mummy_paine17}, // $paine16
	{fnum::mummy_paine17, 178, fnum::mummy_paine18}, // $paine17
	{fnum::mummy_paine18, 179, fnum::mummy_paine19}, // $paine18
	{fnum::mummy_paine19, 180, fnum::mummy_paine20}, // $paine19
	{fnum::mummy_paine20, 181, fnum::mummy_paine21}, // $paine20
	{fnum::mummy_paine21, 182, fnum::mummy_paine22}, // $paine21
	{fnum::mummy_paine22, 183, fnum::mummy_paine23}, // $paine22
	{fnum::mummy_paine23, 184, fnum::mummy_paine24}, // $paine23
	{fnum::mummy_paine24, 185, fnum::mummy_paine25}, // $paine24
	{fnum::mummy_paine25, 186, fnum::mummy_paine26, [] (Ent self) { qc::ai_painforward (self, 5.0f); }}, // $paine25
	{fnum::mummy_paine26, 187, fnum::mummy_paine27, [] (Ent self) { qc::ai_painforward (self, 3.0f); }}, // $paine26
	{fnum::mummy_paine27, 188, fnum::mummy_paine28, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $paine27
	{fnum::mummy_paine28, 189, fnum::mummy_paine29, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paine28
	{fnum::mummy_paine29, 190, fnum::mummy_paine30}, // $paine29
	{fnum::mummy_paine30, 191, fnum::mummy_run1}, // $paine30

	// rogue_mummy.qc:435
	{fnum::mummy_sleep, 172, fnum::mummy_sleep, [] (Ent) { qc::ai_stand (); }}, // $paine11
};
// clang-format on
extern const game::FrameTable rogue_mummy_frames {frames_rogue_mummy, (int)Q_COUNTOF (frames_rogue_mummy)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void mummyGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::mummyGrenadeTouch ();
	QCPP_DONEG ();
}
void mummyFireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::mummyFireGrenade (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void mummy_missile ()
{
	float* const qg = qcvm->globals;
	qc::mummy_missile ();
	QCPP_DONEG ();
}
void mummy_die ()
{
	float* const qg = qcvm->globals;
	qc::mummy_die (game::self ());
	QCPP_DONEG ();
}
void mummy_pain ()
{
	float* const qg = qcvm->globals;
	qc::mummy_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void mummy_wake ()
{
	float* const qg = qcvm->globals;
	qc::mummy_wake (game::self ());
	QCPP_DONEG ();
}
void monster_mummy ()
{
	float* const qg = qcvm->globals;
	qc::monster_mummy (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
