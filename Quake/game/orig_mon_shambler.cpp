// orig_mon_shambler.cpp -- the game code of QuakeC's orig_mon_shambler.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/orig_mon_shambler.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_shambler.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"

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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int sham_stand1 = 5887;
constexpr int sham_stand2 = 5888;
constexpr int sham_stand3 = 5889;
constexpr int sham_stand4 = 5890;
constexpr int sham_stand5 = 5891;
constexpr int sham_stand6 = 5892;
constexpr int sham_stand7 = 5893;
constexpr int sham_stand8 = 5894;
constexpr int sham_stand9 = 5895;
constexpr int sham_stand10 = 5896;
constexpr int sham_stand11 = 5897;
constexpr int sham_stand12 = 5898;
constexpr int sham_stand13 = 5899;
constexpr int sham_stand14 = 5900;
constexpr int sham_stand15 = 5901;
constexpr int sham_stand16 = 5902;
constexpr int sham_stand17 = 5903;
constexpr int sham_walk1 = 5904;
constexpr int sham_walk2 = 5905;
constexpr int sham_walk3 = 5906;
constexpr int sham_walk4 = 5907;
constexpr int sham_walk5 = 5908;
constexpr int sham_walk6 = 5909;
constexpr int sham_walk7 = 5910;
constexpr int sham_walk8 = 5911;
constexpr int sham_walk9 = 5912;
constexpr int sham_walk10 = 5913;
constexpr int sham_walk11 = 5914;
constexpr int sham_walk12 = 5915;
constexpr int sham_run1 = 5916;
constexpr int sham_run2 = 5917;
constexpr int sham_run3 = 5918;
constexpr int sham_run4 = 5919;
constexpr int sham_run5 = 5920;
constexpr int sham_run6 = 5921;
constexpr int sham_smash1 = 5922;
constexpr int sham_smash2 = 5923;
constexpr int sham_smash3 = 5924;
constexpr int sham_smash4 = 5925;
constexpr int sham_smash5 = 5926;
constexpr int sham_smash6 = 5927;
constexpr int sham_smash7 = 5928;
constexpr int sham_smash8 = 5929;
constexpr int sham_smash9 = 5930;
constexpr int sham_smash10 = 5931;
constexpr int sham_smash11 = 5932;
constexpr int sham_smash12 = 5933;
constexpr int ShamClaw = 5934;
constexpr int sham_swingl1 = 5935;
constexpr int sham_swingl2 = 5936;
constexpr int sham_swingl3 = 5937;
constexpr int sham_swingl4 = 5938;
constexpr int sham_swingl5 = 5939;
constexpr int sham_swingl6 = 5940;
constexpr int sham_swingl7 = 5941;
constexpr int sham_swingl8 = 5942;
constexpr int sham_swingl9 = 5943;
constexpr int sham_swingr1 = 5944;
constexpr int sham_swingr2 = 5945;
constexpr int sham_swingr3 = 5946;
constexpr int sham_swingr4 = 5947;
constexpr int sham_swingr5 = 5948;
constexpr int sham_swingr6 = 5949;
constexpr int sham_swingr7 = 5950;
constexpr int sham_swingr8 = 5951;
constexpr int sham_swingr9 = 5952;
constexpr int sham_melee = 5953;
constexpr int CastLightning = 5954;
constexpr int sham_magic1 = 5955;
constexpr int sham_magic2 = 5956;
constexpr int sham_magic3 = 5957;
constexpr int sham_magic4 = 5958;
constexpr int sham_magic5 = 5959;
constexpr int sham_magic6 = 5960;
constexpr int sham_magic9 = 5961;
constexpr int sham_magic10 = 5962;
constexpr int sham_magic11 = 5963;
constexpr int sham_magic12 = 5964;
constexpr int sham_pain1 = 5965;
constexpr int sham_pain2 = 5966;
constexpr int sham_pain3 = 5967;
constexpr int sham_pain4 = 5968;
constexpr int sham_pain5 = 5969;
constexpr int sham_pain6 = 5970;
constexpr int sham_pain = 5971;
constexpr int ShamblerDropImpl = 5972;
constexpr int ShamblerDrop = 5973;
constexpr int sham_death1 = 5974;
constexpr int sham_death2 = 5975;
constexpr int sham_death3 = 5976;
constexpr int sham_death4 = 5977;
constexpr int sham_death5 = 5978;
constexpr int sham_death6 = 5979;
constexpr int sham_death7 = 5980;
constexpr int sham_death8 = 5981;
constexpr int sham_death9 = 5982;
constexpr int sham_death10 = 5983;
constexpr int sham_death11 = 5984;
constexpr int sham_die = 5985;
constexpr int monster_shambler_precache = 5986;
constexpr int monster_shambler = 5987;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_bolt_mdl {55595}; // "progs/bolt.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_shams_mdl {53716}; // "progs/h_shams.mdl"
constexpr game::StrImm progs_s_light_mdl {55594}; // "progs/s_light.mdl"
constexpr game::StrImm progs_shambler_mdl {55478}; // "progs/shambler.mdl"
constexpr game::StrImm shambler_melee1_wav {55601}; // "shambler/melee1.wav"
constexpr game::StrImm shambler_melee2_wav {55602}; // "shambler/melee2.wav"
constexpr game::StrImm shambler_sattck1_wav {55596}; // "shambler/sattck1.wav"
constexpr game::StrImm shambler_sboom_wav {55597}; // "shambler/sboom.wav"
constexpr game::StrImm shambler_sdeath_wav {55598}; // "shambler/sdeath.wav"
constexpr game::StrImm shambler_shurt2_wav {55599}; // "shambler/shurt2.wav"
constexpr game::StrImm shambler_sidle_wav {55600}; // "shambler/sidle.wav"
constexpr game::StrImm shambler_smack_wav {55603}; // "shambler/smack.wav"
constexpr game::StrImm shambler_ssight_wav {53631}; // "shambler/ssight.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_shambler.qc:68
static void sham_walk12_act (Ent)
{
	QCPP_VM ();
	// void() sham_walk12      =[      $walk12,       sham_walk1 ] {ai_walk(7);
	bool t0;
	qc::ai_walk (7.0f);
	// if(random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shambler/sidle.wav", 1, ATTN_IDLE);};
		qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_sidle_wav, 1.0f, qk::ATTN_IDLE);
	}
}

// orig_mon_shambler.qc:77
static void sham_run6_act (Ent)
{
	QCPP_VM ();
	// void() sham_run6       =[      $run6,        sham_run1      ] {ai_run(20);
	bool t0;
	qc::ai_run (20.0f);
	// if(random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shambler/sidle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_sidle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// };
}

// orig_mon_shambler.qc:82
static void sham_smash1_act (Ent self)
{
	QCPP_VM ();
	// void() sham_smash1     =[      $smash1,       sham_smash2    ] {
	// sound(self, CHAN_VOICE, "shambler/melee1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_melee1_wav, 1.0f, qk::ATTN_NORM);
	// ai_charge(2);};
	qc::ai_charge (self, 2.0f);
}

// orig_mon_shambler.qc:93
static void sham_smash10_act (Ent)
{
	QCPP_VM ();
	// void() sham_smash10    =[      $smash10,      sham_smash11   ] {
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// ai_charge(0);
	qc::ai_charge (game::self (), 0.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, TRUE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, 0.0f, 1.0f));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		return;
	}
	// ldmg = (random() + random() + random()) * 40;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 40.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// sound(self, CHAN_VOICE, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_smack_wav, 1.0f, qk::ATTN_NORM);
	// SpawnMeatSpray (self.origin + v_forward*16, crandom() * 100 * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI (qc::crandom () * 100.0f);
	qc::SpawnMeatSpray (game::self (), v0, QF (t0) * G->v_right);
	// SpawnMeatSpray (self.origin + v_forward*16, crandom() * 100 * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI (qc::crandom () * 100.0f);
	qc::SpawnMeatSpray (game::self (), v0, QF (t0) * G->v_right);
	// };
}

// orig_mon_shambler.qc:114
static void sham_smash12_act (Ent self)
{
	QCPP_VM ();
	// void() sham_smash12    =[      $smash12,      sham_run1       ] {ai_charge(4); if(MG3_ShamblerCasts()) self.think = sham_magic1;}; // (Dawn of the Machine's ski
	float t0;
	qc::ai_charge (self, 4.0f);
	t0 = qc::MG3_ShamblerCasts (self) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::think, G->sham_magic1);
	}
}

// orig_mon_shambler.qc:119
void ShamClaw (float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShamClaw);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// ai_charge(10);
	qc::ai_charge (game::self (), 10.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, TRUE, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, 1.0f, 0.0f));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// ldmg = (random() + random() + random()) * 20;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 20.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// sound(self, CHAN_VOICE, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_smack_wav, 1.0f, qk::ATTN_NORM);
	// if(side)
	if (side != 0.0f)
	{
		// makevectors(self.angles);
		bi::makevectors (E (G->self)->angles);
		// SpawnMeatSpray (self.origin + v_forward*16, side * v_right);
		v0 = E (G->self)->origin + (G->v_forward * 16.0f);
		qc::SpawnMeatSpray (game::self (), v0, side * G->v_right);
	}
	// };
}

// orig_mon_shambler.qc:143
static void sham_swingl1_act (Ent self)
{
	QCPP_VM ();
	// void() sham_swingl1    =[      $swingl1,      sham_swingl2   ] {
	// sound(self, CHAN_VOICE, "shambler/melee2.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_melee2_wav, 1.0f, qk::ATTN_NORM);
	// ai_charge(5);};
	qc::ai_charge (self, 5.0f);
}

// orig_mon_shambler.qc:153
static void sham_swingl9_act (Ent self)
{
	QCPP_VM ();
	// void() sham_swingl9 =[      $swingl9,      sham_run1  ] {
	float t0;
	// ai_charge(8);
	qc::ai_charge (self, 8.0f);
	// if(MG3_ShamblerCasts())
	t0 = qc::MG3_ShamblerCasts (self) != 0.0f;
	if (QI (t0))
	{
		// self.think = sham_magic1; // QVR: Dawn of the Machine's skill 3: its lightning after 3-4 blows (vr_mg3_bn.qc)
		self.set (&qfields::think, G->sham_magic1);
		// };
		return;
	}
	// else if(random()<0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// self.think = sham_swingr1;
		self.set (&qfields::think, G->sham_swingr1);
	}
	// };
}

// orig_mon_shambler.qc:161
static void sham_swingr1_act (Ent self)
{
	QCPP_VM ();
	// void() sham_swingr1    =[      $swingr1,      sham_swingr2   ] {
	// sound(self, CHAN_VOICE, "shambler/melee1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_melee1_wav, 1.0f, qk::ATTN_NORM);
	// ai_charge(1);};
	qc::ai_charge (self, 1.0f);
}

// orig_mon_shambler.qc:171
static void sham_swingr9_act (Ent self)
{
	QCPP_VM ();
	// void() sham_swingr9 =[      $swingr9,      sham_run1  ] {ai_charge(1);
	float t0;
	qc::ai_charge (self, 1.0f);
	// ai_charge(10);
	qc::ai_charge (self, 10.0f);
	// if(MG3_ShamblerCasts())
	t0 = qc::MG3_ShamblerCasts (self) != 0.0f;
	if (QI (t0))
	{
		// self.think = sham_magic1; // QVR: Dawn of the Machine's skill 3 (vr_mg3_bn.qc)
		self.set (&qfields::think, G->sham_magic1);
		// };
		return;
	}
	// else if(random()<0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// self.think = sham_swingl1;
		self.set (&qfields::think, G->sham_swingl1);
	}
	// };
}

// orig_mon_shambler.qc:180
void sham_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_melee);
	float chance;
	// chance = random();
	chance = qbi::random ();
	// if(chance > 0.6 || self.health == 600)
	if (chance > 0.600000024f || self->health == 600.0f)
	{
		// sham_smash1();
		game::playFrame (G->sham_smash1, self);
		// };
		return;
	}
	// else if(chance > 0.3)
	if (chance > 0.300000012f)
	{
		// sham_swingr1();
		game::playFrame (G->sham_swingr1, self);
		// };
		return;
	}
	// sham_swingl1();
	game::playFrame (G->sham_swingl1, self);
	// };
}

// orig_mon_shambler.qc:196
void CastLightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CastLightning);
	achieve::bolt (game::self ());
	glm::vec3 org, dir, ternary, v0;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	// ai_face();
	qc::ai_face (game::self ());
	// org = self.origin + '0 0 40';
	org = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 40.0f);
	// dir = VR_AI_Origin(self.enemy) + (self.enemy.vr_prone ? '0 0 0' : '0 0 16') - org; // QVR: lying down, his box's middle
	v0 = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (E (E (G->self)->enemy)->vr_prone != 0.0f)
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 16.0f);
	}
	dir = (v0 + ternary) - org;
	// dir = VR_AimCone_Bend(normalize(dir), VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	dir = qc::VR_AimCone_Bend (game::self (), qbi::normalize (dir), qk::VR_AIM_NARROW);
	// VR_AI_Lightning(org, dir, 600, TE_LIGHTNING1, 10);
	qc::VR_AI_Lightning (org, dir, 600.0f, TE_LIGHTNING1, 10.0f);
	// };
}

// orig_mon_shambler.qc:215
static void sham_magic3_act (Ent self)
{
	QCPP_VM ();
	// void() sham_magic3     =[      $magic3,       sham_magic4    ] {ai_face();self.nextthink = self.nextthink + 0.2;
	int o;
	qc::ai_face (self);
	self.set (&qfields::nextthink, self->nextthink + 0.200000003f);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// ai_face();
	qc::ai_face (self);
	// self.owner = spawn();
	self.set (&qfields::owner, bi::spawn ());
	// o = self.owner;
	o = self->owner.ofs ();
	// setmodel(o, "progs/s_light.mdl");
	bi::setmodel (Ent (o), qstr::progs_s_light_mdl);
	// setorigin(o, self.origin);
	bi::setorigin (Ent (o), self->origin);
	// o.angles = self.angles;
	Ent (o).set (&qfields::angles, self->angles);
	// o.nextthink = time + 0.7;
	Ent (o).set (&qfields::nextthink, G->time + 0.699999988f);
	// o.think = SUB_Remove;
	Ent (o).set (&qfields::think, G->SUB_Remove);
	// };
}

// orig_mon_shambler.qc:228
static void sham_magic4_act (Ent self)
{
	QCPP_VM ();
	// void() sham_magic4     =[      $magic4,       sham_magic5    ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// self.owner.frame = 1;
	self->owner.set (&qfields::frame, 1.0f);
	// };
}

// orig_mon_shambler.qc:233
static void sham_magic5_act (Ent self)
{
	QCPP_VM ();
	// void() sham_magic5     =[      $magic5,       sham_magic6    ]
	float t0;
	// if(VR_AimCone_Wait(sham_magic5, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->sham_magic5, qk::VR_AIM_NARROW) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// self.owner.frame = 2;
	self->owner.set (&qfields::frame, 2.0f);
	// };
}

// orig_mon_shambler.qc:240
static void sham_magic6_act (Ent)
{
	QCPP_VM ();
	// void() sham_magic6     =[      $magic6,       sham_magic9    ]
	float t0;
	// remove(self.owner);
	bi::remove (E (G->self)->owner);
	// if(MG3_Campaign()) self.count = 0; // (Dawn of the Machine's blows before its lightning: MG3_ShamblerCasts)
	t0 = qc::MG3_Campaign () != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::count, 0.0f);
	}
	// CastLightning();
	qc::CastLightning ();
	// sound(self, CHAN_WEAPON, "shambler/sboom.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::shambler_sboom_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// orig_mon_shambler.qc:251
static void sham_magic11_act (Ent)
{
	QCPP_VM ();
	// void() sham_magic11    =[      $magic11,      sham_magic12   ]
	// if(skill == 3)
	if (G->skill == 3.0f)
	{
		// CastLightning();
		qc::CastLightning ();
	}
	// };
}

// orig_mon_shambler.qc:268
void sham_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_pain);
	float t0;
	// sound(self, CHAN_VOICE, "shambler/shurt2.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_shurt2_wav, 1.0f, qk::ATTN_NORM);
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;        // allready dying, don't go into pain frame
		return;
	}
	// if(random()*400 > damage)
	t0 = qbi::random () * 400.0f;
	if (t0 > damage)
	{
		// return;        // didn't flinch
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 2;
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// sham_pain1();
	game::playFrame (G->sham_pain1);
	// };
}

// orig_mon_shambler.qc:288
void ShamblerDropImpl (Ent entPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShamblerDropImpl);
	float t0;
	// if(!TryEnemyDrop(self, entPlayer, WID_LIGHTNING, 0.5))
	t0 = qc::TryEnemyDrop (G->self, entPlayer, 11.0f, 0.5f);
	if (!QI (t0))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_PROXIMITY_GUN, 0.4))
		t0 = qc::TryEnemyDrop (G->self, entPlayer, 9.0f, 0.400000006f);
		if (!QI (t0))
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_ROCKET_LAUNCHER, 0.4))
			t0 = qc::TryEnemyDrop (G->self, entPlayer, 10.0f, 0.400000006f);
			if (!QI (t0))
			{
				// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_NAILGUN, 0.2))
				t0 = qc::TryEnemyDrop (G->self, entPlayer, 7.0f, 0.200000003f);
				if (!QI (t0))
				{
					// if(!TryEnemyDrop(self, entPlayer, WID_NAILGUN, 0.2))
					t0 = qc::TryEnemyDrop (G->self, entPlayer, 6.0f, 0.200000003f);
					if (!QI (t0))
					{
						// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_SHOTGUN, 0.1))
						t0 = qc::TryEnemyDrop (G->self, entPlayer, 5.0f, 0.100000001f);
						if (!QI (t0))
						{
							// if(!TryEnemyDrop(self, entPlayer, WID_SHOTGUN, 0.1))
							t0 = qc::TryEnemyDrop (G->self, entPlayer, 4.0f, 0.100000001f);
							if (!QI (t0))
							{
								// if(!TryEnemyDrop(self, entPlayer, WID_AXE, 0.1))
								t0 = qc::TryEnemyDrop (G->self, entPlayer, 2.0f, 0.100000001f);
								if (!QI (t0))
								{
									// if(!TryEnemyDrop(self, entPlayer, WID_MJOLNIR, 0.1))
									t0 = qc::TryEnemyDrop (G->self, entPlayer, 3.0f, 0.100000001f);
									if (!QI (t0))
									{
									}
									// }
								}
							}
						}
					}
				}
			}
		}
	}
}

// orig_mon_shambler.qc:302
void ShamblerDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShamblerDrop);
	const Ent self = game::self ();
	int entPlayer, t0;
	// entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop ().ofs ();
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(entPlayer != world)
	if (entPlayer != G->world.ofs ())
	{
		// if(ShouldDropEnemyWpn(0.45)) { ShamblerDropImpl(entPlayer); }
		t0 = QI (qc::ShouldDropEnemyWpn (0.449999988f) != 0.0f);
		if (t0)
		{
			qc::ShamblerDropImpl (Ent (entPlayer));
		}
		// if(ShouldDropEnemyWpn(0.45)) { ShamblerDropImpl(entPlayer); }
		t0 = QI (qc::ShouldDropEnemyWpn (0.449999988f) != 0.0f);
		if (t0)
		{
			qc::ShamblerDropImpl (Ent (entPlayer));
		}
		// }
	}
}

// orig_mon_shambler.qc:329
void sham_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_die);
	const Ent self = game::self ();
	// if(self.health < -60)
	if (self->health < -60.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		// ThrowHead ("progs/h_shams.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_shams_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// ShamblerDrop();
		qc::ShamblerDrop ();
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "shambler/sdeath.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_sdeath_wav, 1.0f, qk::ATTN_NORM);
	// sham_death1();
	game::playFrame (G->sham_death1);
	// };
}

// orig_mon_shambler.qc:350
void monster_shambler_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shambler_precache);
	// precache_model("progs/shambler.mdl");
	bi::precache_model (qstr::progs_shambler_mdl);
	// precache_model("progs/s_light.mdl");
	bi::precache_model (qstr::progs_s_light_mdl);
	// precache_model("progs/h_shams.mdl");
	bi::precache_model (qstr::progs_h_shams_mdl);
	// precache_model("progs/bolt.mdl");
	bi::precache_model (qstr::progs_bolt_mdl);
	// precache_sound("shambler/sattck1.wav");
	bi::precache_sound (qstr::shambler_sattck1_wav);
	// precache_sound("shambler/sboom.wav");
	bi::precache_sound (qstr::shambler_sboom_wav);
	// precache_sound("shambler/sdeath.wav");
	bi::precache_sound (qstr::shambler_sdeath_wav);
	// precache_sound("shambler/shurt2.wav");
	bi::precache_sound (qstr::shambler_shurt2_wav);
	// precache_sound("shambler/sidle.wav");
	bi::precache_sound (qstr::shambler_sidle_wav);
	// precache_sound("shambler/ssight.wav");
	bi::precache_sound (qstr::shambler_ssight_wav);
	// precache_sound("shambler/melee1.wav");
	bi::precache_sound (qstr::shambler_melee1_wav);
	// precache_sound("shambler/melee2.wav");
	bi::precache_sound (qstr::shambler_melee2_wav);
	// precache_sound("shambler/smack.wav");
	bi::precache_sound (qstr::shambler_smack_wav);
	// }
}

/*QUAKED monster_shambler (1 0 0) (-32 -32 -24) (32 32 64) Ambush
*/
// orig_mon_shambler.qc:370
void monster_shambler (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shambler);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_shambler, $death11, $death1, -1, -1); // VR: knocked down (vr_knockdown.qc): its death backwards
	qc::VR_Knockdown_SetupReverse (self, G->cvarh_vr_knockdown_chance_shambler, 93.0f, 83.0f, -1.0f, -1.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// monster_shambler_precache();
	qc::monster_shambler_precache ();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	}
	if ((t0 && t1) && !self->cnt)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 600;
	self.set (&qfields::health, 600.0f);
	// self.th_stand = sham_stand1;
	self.set (&qfields::th_stand, G->sham_stand1);
	// self.th_walk = sham_walk1;
	self.set (&qfields::th_walk, G->sham_walk1);
	// self.th_run = sham_run1;
	self.set (&qfields::th_run, G->sham_run1);
	// self.th_die = sham_die;
	self.set (&qfields::th_die, G->sham_die);
	// self.th_melee = sham_melee;
	self.set (&qfields::th_melee, G->sham_melee);
	// self.th_missile = sham_magic1;
	self.set (&qfields::th_missile, G->sham_magic1);
	// self.th_pain = sham_pain;
	self.set (&qfields::th_pain, G->sham_pain);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		// self.use = shambler_start;
		self.set (&qfields::use, G->shambler_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, "progs/shambler.mdl");
	bi::setmodel (self, qstr::progs_shambler_mdl);
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	bi::setsize (self, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_shambler[] = {
	// orig_mon_shambler.qc:39
	{fnum::sham_stand1, 0, fnum::sham_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::sham_stand2, 1, fnum::sham_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::sham_stand3, 2, fnum::sham_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::sham_stand4, 3, fnum::sham_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::sham_stand5, 4, fnum::sham_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::sham_stand6, 5, fnum::sham_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::sham_stand7, 6, fnum::sham_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::sham_stand8, 7, fnum::sham_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::sham_stand9, 8, fnum::sham_stand10, [] (Ent) { qc::ai_stand (); }}, // $stand9
	{fnum::sham_stand10, 9, fnum::sham_stand11, [] (Ent) { qc::ai_stand (); }}, // $stand10
	{fnum::sham_stand11, 10, fnum::sham_stand12, [] (Ent) { qc::ai_stand (); }}, // $stand11
	{fnum::sham_stand12, 11, fnum::sham_stand13, [] (Ent) { qc::ai_stand (); }}, // $stand12
	{fnum::sham_stand13, 12, fnum::sham_stand14, [] (Ent) { qc::ai_stand (); }}, // $stand13
	{fnum::sham_stand14, 13, fnum::sham_stand15, [] (Ent) { qc::ai_stand (); }}, // $stand14
	{fnum::sham_stand15, 14, fnum::sham_stand16, [] (Ent) { qc::ai_stand (); }}, // $stand15
	{fnum::sham_stand16, 15, fnum::sham_stand17, [] (Ent) { qc::ai_stand (); }}, // $stand16
	{fnum::sham_stand17, 16, fnum::sham_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand17

	// orig_mon_shambler.qc:57
	{fnum::sham_walk1, 17, fnum::sham_walk2, [] (Ent) { qc::ai_walk (10.0f); }}, // $walk1
	{fnum::sham_walk2, 18, fnum::sham_walk3, [] (Ent) { qc::ai_walk (9.0f); }}, // $walk2
	{fnum::sham_walk3, 19, fnum::sham_walk4, [] (Ent) { qc::ai_walk (9.0f); }}, // $walk3
	{fnum::sham_walk4, 20, fnum::sham_walk5, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk4
	{fnum::sham_walk5, 21, fnum::sham_walk6, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk5
	{fnum::sham_walk6, 22, fnum::sham_walk7, [] (Ent) { qc::ai_walk (12.0f); }}, // $walk6
	{fnum::sham_walk7, 23, fnum::sham_walk8, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk7
	{fnum::sham_walk8, 24, fnum::sham_walk9, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk8
	{fnum::sham_walk9, 25, fnum::sham_walk10, [] (Ent) { qc::ai_walk (13.0f); }}, // $walk9
	{fnum::sham_walk10, 26, fnum::sham_walk11, [] (Ent) { qc::ai_walk (9.0f); }}, // $walk10
	{fnum::sham_walk11, 27, fnum::sham_walk12, [] (Ent) { qc::ai_walk (7.0f); }}, // $walk11
	{fnum::sham_walk12, 28, fnum::sham_walk1, sham_walk12_act}, // $walk12

	// orig_mon_shambler.qc:72
	{fnum::sham_run1, 29, fnum::sham_run2, [] (Ent) { qc::ai_run (20.0f); }}, // $run1
	{fnum::sham_run2, 30, fnum::sham_run3, [] (Ent) { qc::ai_run (24.0f); }}, // $run2
	{fnum::sham_run3, 31, fnum::sham_run4, [] (Ent) { qc::ai_run (20.0f); }}, // $run3
	{fnum::sham_run4, 32, fnum::sham_run5, [] (Ent) { qc::ai_run (20.0f); }}, // $run4
	{fnum::sham_run5, 33, fnum::sham_run6, [] (Ent) { qc::ai_run (24.0f); }}, // $run5
	{fnum::sham_run6, 34, fnum::sham_run1, sham_run6_act}, // $run6

	// orig_mon_shambler.qc:82
	{fnum::sham_smash1, 35, fnum::sham_smash2, sham_smash1_act}, // $smash1
	{fnum::sham_smash2, 36, fnum::sham_smash3, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $smash2
	{fnum::sham_smash3, 37, fnum::sham_smash4, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $smash3
	{fnum::sham_smash4, 38, fnum::sham_smash5, [] (Ent self) { qc::ai_charge (self, 5.0f); }}, // $smash4
	{fnum::sham_smash5, 39, fnum::sham_smash6, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $smash5
	{fnum::sham_smash6, 40, fnum::sham_smash7, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $smash6
	{fnum::sham_smash7, 41, fnum::sham_smash8, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash7
	{fnum::sham_smash8, 42, fnum::sham_smash9, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash8
	{fnum::sham_smash9, 43, fnum::sham_smash10, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash9
	{fnum::sham_smash10, 44, fnum::sham_smash11, sham_smash10_act}, // $smash10
	{fnum::sham_smash11, 45, fnum::sham_smash12, [] (Ent self) { qc::ai_charge (self, 5.0f); }}, // $smash11
	{fnum::sham_smash12, 46, fnum::sham_run1, sham_smash12_act}, // $smash12

	// orig_mon_shambler.qc:143
	{fnum::sham_swingl1, 56, fnum::sham_swingl2, sham_swingl1_act}, // $swingl1
	{fnum::sham_swingl2, 57, fnum::sham_swingl3, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $swingl2
	{fnum::sham_swingl3, 58, fnum::sham_swingl4, [] (Ent self) { qc::ai_charge (self, 7.0f); }}, // $swingl3
	{fnum::sham_swingl4, 59, fnum::sham_swingl5, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $swingl4
	{fnum::sham_swingl5, 60, fnum::sham_swingl6, [] (Ent self) { qc::ai_charge (self, 7.0f); }}, // $swingl5
	{fnum::sham_swingl6, 61, fnum::sham_swingl7, [] (Ent self) { qc::ai_charge (self, 9.0f); }}, // $swingl6
	{fnum::sham_swingl7, 62, fnum::sham_swingl8, [] (Ent self) { qc::ai_charge (self, 5.0f); qc::ShamClaw (250.0f); }}, // $swingl7
	{fnum::sham_swingl8, 63, fnum::sham_swingl9, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $swingl8
	{fnum::sham_swingl9, 64, fnum::sham_run1, sham_swingl9_act}, // $swingl9

	// orig_mon_shambler.qc:161
	{fnum::sham_swingr1, 47, fnum::sham_swingr2, sham_swingr1_act}, // $swingr1
	{fnum::sham_swingr2, 48, fnum::sham_swingr3, [] (Ent self) { qc::ai_charge (self, 8.0f); }}, // $swingr2
	{fnum::sham_swingr3, 49, fnum::sham_swingr4, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $swingr3
	{fnum::sham_swingr4, 50, fnum::sham_swingr5, [] (Ent self) { qc::ai_charge (self, 7.0f); }}, // $swingr4
	{fnum::sham_swingr5, 51, fnum::sham_swingr6, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $swingr5
	{fnum::sham_swingr6, 52, fnum::sham_swingr7, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $swingr6
	{fnum::sham_swingr7, 53, fnum::sham_swingr8, [] (Ent self) { qc::ai_charge (self, 6.0f); qc::ShamClaw (-250.0f); }}, // $swingr7
	{fnum::sham_swingr8, 54, fnum::sham_swingr9, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $swingr8
	{fnum::sham_swingr9, 55, fnum::sham_run1, sham_swingr9_act}, // $swingr9

	// orig_mon_shambler.qc:211
	{fnum::sham_magic1, 65, fnum::sham_magic2, [] (Ent self) { qc::ai_face (self); qc::sound (self, qk::CHAN_WEAPON, qstr::shambler_sattck1_wav, 1.0f, qk::ATTN_NORM); }}, // $magic1
	{fnum::sham_magic2, 66, fnum::sham_magic3, [] (Ent self) { qc::ai_face (self); }}, // $magic2
	{fnum::sham_magic3, 67, fnum::sham_magic4, sham_magic3_act}, // $magic3
	{fnum::sham_magic4, 68, fnum::sham_magic5, sham_magic4_act}, // $magic4
	{fnum::sham_magic5, 69, fnum::sham_magic6, sham_magic5_act}, // $magic5
	{fnum::sham_magic6, 70, fnum::sham_magic9, sham_magic6_act}, // $magic6
	{fnum::sham_magic9, 73, fnum::sham_magic10, [] (Ent) { qc::CastLightning (); }}, // $magic9
	{fnum::sham_magic10, 74, fnum::sham_magic11, [] (Ent) { qc::CastLightning (); }}, // $magic10
	{fnum::sham_magic11, 75, fnum::sham_magic12, sham_magic11_act}, // $magic11
	{fnum::sham_magic12, 76, fnum::sham_run1}, // $magic12

	// orig_mon_shambler.qc:260
	{fnum::sham_pain1, 77, fnum::sham_pain2}, // $pain1
	{fnum::sham_pain2, 78, fnum::sham_pain3}, // $pain2
	{fnum::sham_pain3, 79, fnum::sham_pain4}, // $pain3
	{fnum::sham_pain4, 80, fnum::sham_pain5}, // $pain4
	{fnum::sham_pain5, 81, fnum::sham_pain6}, // $pain5
	{fnum::sham_pain6, 82, fnum::sham_run1}, // $pain6

	// orig_mon_shambler.qc:316
	{fnum::sham_death1, 83, fnum::sham_death2}, // $death1
	{fnum::sham_death2, 84, fnum::sham_death3}, // $death2
	{fnum::sham_death3, 85, fnum::sham_death4, [] (Ent) { qc::ShamblerDrop (); }}, // $death3
	{fnum::sham_death4, 86, fnum::sham_death5}, // $death4
	{fnum::sham_death5, 87, fnum::sham_death6}, // $death5
	{fnum::sham_death6, 88, fnum::sham_death7}, // $death6
	{fnum::sham_death7, 89, fnum::sham_death8}, // $death7
	{fnum::sham_death8, 90, fnum::sham_death9}, // $death8
	{fnum::sham_death9, 91, fnum::sham_death10}, // $death9
	{fnum::sham_death10, 92, fnum::sham_death11}, // $death10
	{fnum::sham_death11, 93, fnum::sham_death11, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death11
};
// clang-format on
extern const game::FrameTable orig_mon_shambler_frames {frames_orig_mon_shambler, (int)Q_COUNTOF (frames_orig_mon_shambler)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ShamClaw ()
{
	float* const qg = qcvm->globals;
	qc::ShamClaw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void sham_melee ()
{
	float* const qg = qcvm->globals;
	qc::sham_melee (game::self ());
	QCPP_DONEG ();
}
void CastLightning ()
{
	float* const qg = qcvm->globals;
	qc::CastLightning ();
	QCPP_DONEG ();
}
void sham_pain ()
{
	float* const qg = qcvm->globals;
	qc::sham_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ShamblerDropImpl ()
{
	float* const qg = qcvm->globals;
	qc::ShamblerDropImpl (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ShamblerDrop ()
{
	float* const qg = qcvm->globals;
	qc::ShamblerDrop ();
	QCPP_DONEG ();
}
void sham_die ()
{
	float* const qg = qcvm->globals;
	qc::sham_die ();
	QCPP_DONEG ();
}
void monster_shambler_precache ()
{
	float* const qg = qcvm->globals;
	qc::monster_shambler_precache ();
	QCPP_DONEG ();
}
void monster_shambler ()
{
	float* const qg = qcvm->globals;
	qc::monster_shambler (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
