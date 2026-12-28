// orig_mon_boss.cpp -- the game code of QuakeC's orig_mon_boss.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_boss.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/orig_mon_boss.h"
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
constexpr int classname = 28;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int target = 90;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int boss_face = 4820;
constexpr int boss_rise1 = 4821;
constexpr int boss_rise2 = 4822;
constexpr int boss_rise3 = 4823;
constexpr int boss_rise4 = 4824;
constexpr int boss_rise5 = 4825;
constexpr int boss_rise6 = 4826;
constexpr int boss_rise7 = 4827;
constexpr int boss_rise8 = 4828;
constexpr int boss_rise9 = 4829;
constexpr int boss_rise10 = 4830;
constexpr int boss_rise11 = 4831;
constexpr int boss_rise12 = 4832;
constexpr int boss_rise13 = 4833;
constexpr int boss_rise14 = 4834;
constexpr int boss_rise15 = 4835;
constexpr int boss_rise16 = 4836;
constexpr int boss_rise17 = 4837;
constexpr int boss_idle1 = 4838;
constexpr int boss_idle2 = 4839;
constexpr int boss_idle3 = 4840;
constexpr int boss_idle4 = 4841;
constexpr int boss_idle5 = 4842;
constexpr int boss_idle6 = 4843;
constexpr int boss_idle7 = 4844;
constexpr int boss_idle8 = 4845;
constexpr int boss_idle9 = 4846;
constexpr int boss_idle10 = 4847;
constexpr int boss_idle11 = 4848;
constexpr int boss_idle12 = 4849;
constexpr int boss_idle13 = 4850;
constexpr int boss_idle14 = 4851;
constexpr int boss_idle15 = 4852;
constexpr int boss_idle16 = 4853;
constexpr int boss_idle17 = 4854;
constexpr int boss_idle18 = 4855;
constexpr int boss_idle19 = 4856;
constexpr int boss_idle20 = 4857;
constexpr int boss_idle21 = 4858;
constexpr int boss_idle22 = 4859;
constexpr int boss_idle23 = 4860;
constexpr int boss_idle24 = 4861;
constexpr int boss_idle25 = 4862;
constexpr int boss_idle26 = 4863;
constexpr int boss_idle27 = 4864;
constexpr int boss_idle28 = 4865;
constexpr int boss_idle29 = 4866;
constexpr int boss_idle30 = 4867;
constexpr int boss_idle31 = 4868;
constexpr int boss_missile1 = 4869;
constexpr int boss_missile2 = 4870;
constexpr int boss_missile3 = 4871;
constexpr int boss_missile4 = 4872;
constexpr int boss_missile5 = 4873;
constexpr int boss_missile6 = 4874;
constexpr int boss_missile7 = 4875;
constexpr int boss_missile8 = 4876;
constexpr int boss_missile9 = 4877;
constexpr int boss_missile10 = 4878;
constexpr int boss_missile11 = 4879;
constexpr int boss_missile12 = 4880;
constexpr int boss_missile13 = 4881;
constexpr int boss_missile14 = 4882;
constexpr int boss_missile15 = 4883;
constexpr int boss_missile16 = 4884;
constexpr int boss_missile17 = 4885;
constexpr int boss_missile18 = 4886;
constexpr int boss_missile19 = 4887;
constexpr int boss_missile20 = 4888;
constexpr int boss_missile21 = 4889;
constexpr int boss_missile22 = 4890;
constexpr int boss_missile23 = 4891;
constexpr int boss_shocka1 = 4892;
constexpr int boss_shocka2 = 4893;
constexpr int boss_shocka3 = 4894;
constexpr int boss_shocka4 = 4895;
constexpr int boss_shocka5 = 4896;
constexpr int boss_shocka6 = 4897;
constexpr int boss_shocka7 = 4898;
constexpr int boss_shocka8 = 4899;
constexpr int boss_shocka9 = 4900;
constexpr int boss_shocka10 = 4901;
constexpr int boss_shockb1 = 4902;
constexpr int boss_shockb2 = 4903;
constexpr int boss_shockb3 = 4904;
constexpr int boss_shockb4 = 4905;
constexpr int boss_shockb5 = 4906;
constexpr int boss_shockb6 = 4907;
constexpr int boss_shockb7 = 4908;
constexpr int boss_shockb8 = 4909;
constexpr int boss_shockb9 = 4910;
constexpr int boss_shockb10 = 4911;
constexpr int boss_shockc1 = 4912;
constexpr int boss_shockc2 = 4913;
constexpr int boss_shockc3 = 4914;
constexpr int boss_shockc4 = 4915;
constexpr int boss_shockc5 = 4916;
constexpr int boss_shockc6 = 4917;
constexpr int boss_shockc7 = 4918;
constexpr int boss_shockc8 = 4919;
constexpr int boss_shockc9 = 4920;
constexpr int boss_shockc10 = 4921;
constexpr int boss_death1 = 4922;
constexpr int boss_death2 = 4923;
constexpr int boss_death3 = 4924;
constexpr int boss_death4 = 4925;
constexpr int boss_death5 = 4926;
constexpr int boss_death6 = 4927;
constexpr int boss_death7 = 4928;
constexpr int boss_death8 = 4929;
constexpr int boss_death9 = 4930;
constexpr int boss_death10 = 4931;
constexpr int boss_missile = 4932;
constexpr int boss_awake = 4933;
constexpr int monster_boss = 4934;
constexpr int lightning_fire = 4935;
constexpr int lightning_use = 4936;
constexpr int event_lightning = 4937;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss1_death_wav {61930}; // "boss1/death.wav"
constexpr game::StrImm boss1_out1_wav {61922}; // "boss1/out1.wav"
constexpr game::StrImm boss1_pain_wav {61941}; // "boss1/pain.wav"
constexpr game::StrImm boss1_sight1_wav {61923}; // "boss1/sight1.wav"
constexpr game::StrImm boss1_throw_wav {61934}; // "boss1/throw.wav"
constexpr game::StrImm lightning {55236}; // "lightning"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm missing_lightning_targets_nl {61942}; // "missing lightning targets\n"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_boss_mdl {56466}; // "progs/boss.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_boss.qc:38
void boss_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_face);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float selectedGate;
	int selectedTarget, t0;
	// if(self.enemy.health <= 0 || random() < 0.02)
	t0 = QI (E (self->enemy)->health <= 0.0f);
	if (!t0)
	{
		t1 = qbi::random () < 0.0199999996f;
	}
	if (QF (t0) || t1)
	{
		// self.enemy = VR_NextPlayer(self.enemy);
		self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		// if(!self.enemy)
		if (!self->enemy)
		{
			// self.enemy = VR_NextPlayer(self.enemy);
			self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		}
		// float selectedGate = self.vr_ai_gate;
	}
	selectedGate = self->vr_ai_gate;
	// entity selectedTarget = self.vr_ai_target;
	selectedTarget = self->vr_ai_target.ofs ();
	// if(!visible(self.enemy) && selectedGate > 0 && selectedTarget == self.enemy)
	t0 = QI (!qc::visible (self, self->enemy));
	t1 = selectedGate > 0.0f;
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = selectedTarget == self->enemy.ofs ();
	}
	if (QF (t0) && t1)
	{
		// self.vr_ai_gate = selectedGate; // Retain the route so the firing-frame check cancels a closed gate.
		self.set (&qfields::vr_ai_gate, selectedGate);
	}
	// ai_face();
	qc::ai_face (self);
	// };
}

// orig_mon_boss.qc:178
static void boss_death9_act (Ent self)
{
	QCPP_VM ();
	// void() boss_death9 = [$death9, boss_death10]
	// sound(self, CHAN_BODY, "boss1/out1.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// };
}

// orig_mon_boss.qc:186
static void boss_death10_act (Ent)
{
	QCPP_VM ();
	// void() boss_death10 = [$death9, boss_death10]
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);    // FIXME: reliable broadcast
	qc::WriteByte (to::everyone (), G->SVC_KILLEDMONSTER_);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// orig_mon_boss.qc:195
void boss_missile (float r, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile);
	const Ent self = game::self ();
	float t, vel, t0, t2;
	int newmis;
	glm::vec3 offang, org, vec, d, v0;
	// if(r == 0)
	if (r == 0.0f)
	{
		// vel = 450 + random() * 150;
		t0 = qbi::random () * 150.0f;
		vel = 450.0f + t0;
		// else
		// vel = 100 + random() * 150;
	}
	else
	{
		t0 = qbi::random () * 150.0f;
		vel = 100.0f + t0;
		// offang = vectoangles (VR_AI_Origin(self.enemy) - self.origin);
	}
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	offang = bi::vectoangles (QV (OFS_RETURN) - self->origin);
	// makevectors(offang);
	bi::makevectors (offang);
	// org = self.origin + p_x*v_forward + p_y*v_right + p_z*'0 0 1';
	v0 = self->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t0))
	{
		return;
	}
	// if(skill > 1)
	if (G->skill > 1.0f)
	{
		// if(r == 0)
		if (r == 0.0f)
		{
			// t = vlen(VR_AI_Origin(self.enemy) - org) / vel;
			t = qbi::vlen (qc::VR_AI_Origin (self, self->enemy) - org) / vel;
			// vec = VR_AI_Vector(self.enemy.velocity);
			vec = qc::VR_AI_Vector (self, E (self->enemy)->velocity);
			// vec_z = 0;
			vec.z = 0.0f;
			// d = VR_AI_Origin(self.enemy) + t * vec;
			d = qc::VR_AI_Origin (self, self->enemy) + (t * vec);
			// else
			// d = VR_AI_Origin(self.enemy);
		}
		else
		{
			d = qc::VR_AI_Origin (self, self->enemy);
			// else
			// d = VR_AI_Origin(self.enemy);
		}
	}
	else
	{
		d = qc::VR_AI_Origin (self, self->enemy);
		// vec = normalize(d - org);
	}
	vec = qbi::normalize (d - org);
	// newmis = launch_spike(org, vec);
	newmis = qc::launch_spike (org, vec).ofs ();
	// setmodel(newmis, "progs/lavaball.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_lavaball_mdl);
	// newmis.avelocity = '200 100 300';
	Ent (newmis).set (&qfields::avelocity, glm::vec3 (200.0f, 100.0f, 300.0f));
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (newmis), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// newmis.velocity = vec * vel;
	Ent (newmis).set (&qfields::velocity, vec * vel);
	// if(r == 1)
	if (r == 1.0f)
	{
		// newmis.velocity_x = newmis.velocity_x + crandom() * 100;
		t0 = E (newmis)->velocity.x;
		t2 = qc::crandom () * 100.0f;
		t0 = t0 + t2;
		QSETF (newmis, fld::velocity, 354514, t0);
		// newmis.velocity_y = newmis.velocity_y + crandom() * 100;
		t0 = E (newmis)->velocity.y;
		t2 = qc::crandom () * 100.0f;
		t0 = t0 + t2;
		QSETF (newmis, fld::velocity_y, 354520, t0);
		// newmis.velocity_z = newmis.velocity_z + crandom() * 100;
		t0 = E (newmis)->velocity.z;
		t2 = qc::crandom () * 100.0f;
		t0 = t0 + t2;
		QSETF (newmis, fld::velocity_z, 354526, t0);
	}
	// newmis.touch = T_MissileTouch; // rocket explosion
	Ent (newmis).set (&qfields::touch, G->T_MissileTouch);
	// sound(self, CHAN_WEAPON, "boss1/throw.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::boss1_throw_wav, 1.0f, G->TRUE_);
	// if(self.enemy.health <= 0)
	if (E (self->enemy)->health <= 0.0f)
	{
		// boss_idle1();
		game::playFrame (G->boss_idle1);
	}
	// };
}

// orig_mon_boss.qc:265
void boss_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_awake);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// setmodel(self, "progs/boss.mdl");
	bi::setmodel (self, qstr::progs_boss_mdl);
	// setsize(self, '-128 -128 -24', '128 128 256');
	bi::setsize (self, glm::vec3 (-128.0f, -128.0f, -24.0f), glm::vec3 (128.0f, 128.0f, 256.0f));
	// if(skill == 0)
	if (G->skill == 0.0f)
	{
		// self.health = 1;
		self.set (&qfields::health, 1.0f);
		// else
		// self.health = 3;
	}
	else
	{
		self.set (&qfields::health, 3.0f);
		// self.enemy = activator;
	}
	self.set (&qfields::enemy, G->activator);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// boss_rise1();
	game::playFrame (G->boss_rise1, self);
	// };
}

/*QUAKED monster_boss (1 0 0) (-128 -128 -24) (128 128 256)
*/
// orig_mon_boss.qc:292
void monster_boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_boss);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/boss.mdl");
	bi::precache_model (qstr::progs_boss_mdl);
	// precache_model("progs/lavaball.mdl");
	bi::precache_model (qstr::progs_lavaball_mdl);
	// precache_sound("weapons/rocket1i.wav");
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound("boss1/out1.wav");
	bi::precache_sound (qstr::boss1_out1_wav);
	// precache_sound("boss1/sight1.wav");
	bi::precache_sound (qstr::boss1_sight1_wav);
	// precache_sound("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// precache_sound("boss1/throw.wav");
	bi::precache_sound (qstr::boss1_throw_wav);
	// precache_sound("boss1/pain.wav");
	bi::precache_sound (qstr::boss1_pain_wav);
	// precache_sound("boss1/death.wav");
	bi::precache_sound (qstr::boss1_death_wav);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = boss_awake;
	self.set (&qfields::use, G->boss_awake);
	// };
}

// orig_mon_boss.qc:321
void lightning_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lightning_fire);
	glm::vec3 p1, p2, v0;
	// if(time >= lightning_end)
	if (G->time >= G->lightning_end)
	{
		// self = le1;
		G->self = G->le1;
		// door_go_down();
		qc::door_go_down (game::self ());
		// self = le2;
		G->self = G->le2;
		// door_go_down();
		qc::door_go_down (game::self ());
		// return;
		return;
	}
	// p1 = (le1.mins + le1.maxs) * 0.5;
	p1 = (E (G->le1)->mins + E (G->le1)->maxs) * 0.5f;
	// p1_z = le1.absmin_z - 16;
	p1.z = E (G->le1)->absmin.z - 16.0f;
	// p2 = (le2.mins + le2.maxs) * 0.5;
	p2 = (E (G->le2)->mins + E (G->le2)->maxs) * 0.5f;
	// p2_z = le2.absmin_z - 16;
	p2.z = E (G->le2)->absmin.z - 16.0f;
	// p2 = p2 - normalize(p2-p1)*100;
	v0 = qbi::normalize (p2 - p1) * 100.0f;
	p2 = p2 - v0;
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = lightning_fire;
	game::self ().set (&qfields::think, G->lightning_fire);
	// WriteByte(MSG_ALL, SVC_TEMPENTITY);
	qc::WriteByte (to::everyone (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_ALL, TE_LIGHTNING3);
	qc::WriteByte (to::everyone (), G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity(MSG_ALL, world);
	qc::WriteEntity (to::everyone (), G->world);
	// WriteByte(MSG_ALL, 0); /* disambiguator ./
	qc::WriteByte (to::everyone (), 0.0f);
	// WriteVec3(MSG_ALL, p1);
	qc::WriteVec3 (to::everyone (), p1);
	// WriteVec3(MSG_ALL, p2);
	qc::WriteVec3 (to::everyone (), p2);
	// };
}

// orig_mon_boss.qc:354
void lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lightning_use);
	float t0, t1;
	// if(lightning_end >= time + 1)
	if (G->lightning_end >= (G->time + 1.0f))
	{
		// return;
		return;
	}
	// le1 = find(world, target, "lightning");
	G->le1 = Ent (bi::find (G->world, fld::target, qstr::lightning).ofs ());
	// le2 = find(le1, target, "lightning");
	G->le2 = Ent (bi::find (G->le1, fld::target, qstr::lightning).ofs ());
	// if(!le1 || !le2)
	t1 = QCPP_ENOT (G->le2);
	if (QCPP_ENOT (G->le1) || t1)
	{
		// objerror("missing lightning targets\n");
		bi::objerror (qstr::missing_lightning_targets_nl);
		// return;
		return;
	}
	// (le1.state != STATE_TOP && le1.state != STATE_BOTTOM)
	t0 = E (G->le1)->state != G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = E (G->le1)->state != G->TRUE_;
	}
	t0 = t0 && t1;
	// || (le2.state != STATE_TOP && le2.state != STATE_BOTTOM)
	if (!QI (t0))
	{
		t1 = E (G->le2)->state != G->cVR_OffHand && E (G->le2)->state != G->TRUE_;
	}
	t0 = t0 || t1;
	// || (le1.state != le2.state))
	if (!QI (t0))
	{
		t1 = E (G->le1)->state != E (G->le2)->state;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// le1.nextthink = -1;
	G->le1.set (&qfields::nextthink, -1.0f);
	// le2.nextthink = -1;
	G->le2.set (&qfields::nextthink, -1.0f);
	// lightning_end = time + 2;
	G->lightning_end = G->time + 2.0f;
	// sound(self, CHAN_VOICE, "misc/power.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_power_wav, 1.0f, G->TRUE_);
	// lightning_fire();
	qc::lightning_fire ();
	// self = find(world, classname, "monster_boss");
	G->self = Ent (bi::find (G->world, fld::classname, qstr::monster_boss).ofs ());
	// if(!self)
	if (!G->self)
	{
		// return;
		return;
	}
	// self.enemy = activator;
	game::self ().set (&qfields::enemy, G->activator);
	// if(le1.state == STATE_TOP && self.health > 0)
	if (E (G->le1)->state == G->cVR_OffHand && E (G->self)->health > 0.0f)
	{
		// sound(self, CHAN_VOICE, "boss1/pain.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::boss1_pain_wav, 1.0f, G->TRUE_);
		// self.health = self.health - 1;
		game::self ().set (&qfields::health, E (G->self)->health - 1.0f);
		// if(self.health >= 2)
		if (E (G->self)->health >= 2.0f)
		{
			// boss_shocka1();
			game::playFrame (G->boss_shocka1);
			// };
			return;
		}
		// else if(self.health == 1)
		if (E (G->self)->health == 1.0f)
		{
			// boss_shockb1();
			game::playFrame (G->boss_shockb1);
			// };
			return;
		}
		// else if(self.health == 0)
		if (E (G->self)->health == 0.0f)
		{
			// boss_shockc1();
			game::playFrame (G->boss_shockc1);
		}
		// };
	}
}

/*QUAKED event_lightning (0 1 1) (-16 -16 -16) (16 16 16)
Just for boss level.
*/
// orig_mon_boss.qc:406
void event_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::event_lightning);
	// self.use = lightning_use;
	self.set (&qfields::use, G->lightning_use);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_boss[] = {
	// orig_mon_boss.qc:54
	{fnum::boss_rise1, 0, fnum::boss_rise2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, qstr::boss1_out1_wav, 1.0f, G->TRUE_); }}, // $rise1
	{fnum::boss_rise2, 1, fnum::boss_rise3, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_sight1_wav, 1.0f, G->TRUE_); }}, // $rise2
	{fnum::boss_rise3, 2, fnum::boss_rise4}, // $rise3
	{fnum::boss_rise4, 3, fnum::boss_rise5}, // $rise4
	{fnum::boss_rise5, 4, fnum::boss_rise6}, // $rise5
	{fnum::boss_rise6, 5, fnum::boss_rise7}, // $rise6
	{fnum::boss_rise7, 6, fnum::boss_rise8}, // $rise7
	{fnum::boss_rise8, 7, fnum::boss_rise9}, // $rise8
	{fnum::boss_rise9, 8, fnum::boss_rise10}, // $rise9
	{fnum::boss_rise10, 9, fnum::boss_rise11}, // $rise10
	{fnum::boss_rise11, 10, fnum::boss_rise12}, // $rise11
	{fnum::boss_rise12, 11, fnum::boss_rise13}, // $rise12
	{fnum::boss_rise13, 12, fnum::boss_rise14}, // $rise13
	{fnum::boss_rise14, 13, fnum::boss_rise15}, // $rise14
	{fnum::boss_rise15, 14, fnum::boss_rise16}, // $rise15
	{fnum::boss_rise16, 15, fnum::boss_rise17}, // $rise16
	{fnum::boss_rise17, 16, fnum::boss_missile1}, // $rise17

	// orig_mon_boss.qc:76
	{fnum::boss_idle1, 17, fnum::boss_idle2}, // $walk1
	{fnum::boss_idle2, 18, fnum::boss_idle3, [] (Ent self) { qc::boss_face (self); }}, // $walk2
	{fnum::boss_idle3, 19, fnum::boss_idle4, [] (Ent self) { qc::boss_face (self); }}, // $walk3
	{fnum::boss_idle4, 20, fnum::boss_idle5, [] (Ent self) { qc::boss_face (self); }}, // $walk4
	{fnum::boss_idle5, 21, fnum::boss_idle6, [] (Ent self) { qc::boss_face (self); }}, // $walk5
	{fnum::boss_idle6, 22, fnum::boss_idle7, [] (Ent self) { qc::boss_face (self); }}, // $walk6
	{fnum::boss_idle7, 23, fnum::boss_idle8, [] (Ent self) { qc::boss_face (self); }}, // $walk7
	{fnum::boss_idle8, 24, fnum::boss_idle9, [] (Ent self) { qc::boss_face (self); }}, // $walk8
	{fnum::boss_idle9, 25, fnum::boss_idle10, [] (Ent self) { qc::boss_face (self); }}, // $walk9
	{fnum::boss_idle10, 26, fnum::boss_idle11, [] (Ent self) { qc::boss_face (self); }}, // $walk10
	{fnum::boss_idle11, 27, fnum::boss_idle12, [] (Ent self) { qc::boss_face (self); }}, // $walk11
	{fnum::boss_idle12, 28, fnum::boss_idle13, [] (Ent self) { qc::boss_face (self); }}, // $walk12
	{fnum::boss_idle13, 29, fnum::boss_idle14, [] (Ent self) { qc::boss_face (self); }}, // $walk13
	{fnum::boss_idle14, 30, fnum::boss_idle15, [] (Ent self) { qc::boss_face (self); }}, // $walk14
	{fnum::boss_idle15, 31, fnum::boss_idle16, [] (Ent self) { qc::boss_face (self); }}, // $walk15
	{fnum::boss_idle16, 32, fnum::boss_idle17, [] (Ent self) { qc::boss_face (self); }}, // $walk16
	{fnum::boss_idle17, 33, fnum::boss_idle18, [] (Ent self) { qc::boss_face (self); }}, // $walk17
	{fnum::boss_idle18, 34, fnum::boss_idle19, [] (Ent self) { qc::boss_face (self); }}, // $walk18
	{fnum::boss_idle19, 35, fnum::boss_idle20, [] (Ent self) { qc::boss_face (self); }}, // $walk19
	{fnum::boss_idle20, 36, fnum::boss_idle21, [] (Ent self) { qc::boss_face (self); }}, // $walk20
	{fnum::boss_idle21, 37, fnum::boss_idle22, [] (Ent self) { qc::boss_face (self); }}, // $walk21
	{fnum::boss_idle22, 38, fnum::boss_idle23, [] (Ent self) { qc::boss_face (self); }}, // $walk22
	{fnum::boss_idle23, 39, fnum::boss_idle24, [] (Ent self) { qc::boss_face (self); }}, // $walk23
	{fnum::boss_idle24, 40, fnum::boss_idle25, [] (Ent self) { qc::boss_face (self); }}, // $walk24
	{fnum::boss_idle25, 41, fnum::boss_idle26, [] (Ent self) { qc::boss_face (self); }}, // $walk25
	{fnum::boss_idle26, 42, fnum::boss_idle27, [] (Ent self) { qc::boss_face (self); }}, // $walk26
	{fnum::boss_idle27, 43, fnum::boss_idle28, [] (Ent self) { qc::boss_face (self); }}, // $walk27
	{fnum::boss_idle28, 44, fnum::boss_idle29, [] (Ent self) { qc::boss_face (self); }}, // $walk28
	{fnum::boss_idle29, 45, fnum::boss_idle30, [] (Ent self) { qc::boss_face (self); }}, // $walk29
	{fnum::boss_idle30, 46, fnum::boss_idle31, [] (Ent self) { qc::boss_face (self); }}, // $walk30
	{fnum::boss_idle31, 47, fnum::boss_idle1, [] (Ent self) { qc::boss_face (self); }}, // $walk31

	// orig_mon_boss.qc:111
	{fnum::boss_missile1, 57, fnum::boss_missile2, [] (Ent self) { qc::boss_face (self); }}, // $attack1
	{fnum::boss_missile2, 58, fnum::boss_missile3, [] (Ent self) { qc::boss_face (self); }}, // $attack2
	{fnum::boss_missile3, 59, fnum::boss_missile4, [] (Ent self) { qc::boss_face (self); }}, // $attack3
	{fnum::boss_missile4, 60, fnum::boss_missile5, [] (Ent self) { qc::boss_face (self); }}, // $attack4
	{fnum::boss_missile5, 61, fnum::boss_missile6, [] (Ent self) { qc::boss_face (self); }}, // $attack5
	{fnum::boss_missile6, 62, fnum::boss_missile7, [] (Ent self) { qc::boss_face (self); }}, // $attack6
	{fnum::boss_missile7, 63, fnum::boss_missile8, [] (Ent self) { qc::boss_face (self); }}, // $attack7
	{fnum::boss_missile8, 64, fnum::boss_missile9, [] (Ent self) { qc::boss_face (self); }}, // $attack8
	{fnum::boss_missile9, 65, fnum::boss_missile10, [] (Ent) { qc::boss_missile (0.0f, glm::vec3 (100.0f, 100.0f, 200.0f)); }}, // $attack9
	{fnum::boss_missile10, 66, fnum::boss_missile11, [] (Ent self) { qc::boss_face (self); }}, // $attack10
	{fnum::boss_missile11, 67, fnum::boss_missile12, [] (Ent self) { qc::boss_face (self); }}, // $attack11
	{fnum::boss_missile12, 68, fnum::boss_missile13, [] (Ent self) { qc::boss_face (self); }}, // $attack12
	{fnum::boss_missile13, 69, fnum::boss_missile14, [] (Ent self) { qc::boss_face (self); }}, // $attack13
	{fnum::boss_missile14, 70, fnum::boss_missile15, [] (Ent self) { qc::boss_face (self); }}, // $attack14
	{fnum::boss_missile15, 71, fnum::boss_missile16, [] (Ent self) { qc::boss_face (self); }}, // $attack15
	{fnum::boss_missile16, 72, fnum::boss_missile17, [] (Ent self) { qc::boss_face (self); }}, // $attack16
	{fnum::boss_missile17, 73, fnum::boss_missile18, [] (Ent self) { qc::boss_face (self); }}, // $attack17
	{fnum::boss_missile18, 74, fnum::boss_missile19, [] (Ent self) { qc::boss_face (self); }}, // $attack18
	{fnum::boss_missile19, 75, fnum::boss_missile20, [] (Ent self) { qc::boss_face (self); }}, // $attack19
	{fnum::boss_missile20, 76, fnum::boss_missile21, [] (Ent) { qc::boss_missile (0.0f, glm::vec3 (100.0f, -100.0f, 200.0f)); }}, // $attack20
	{fnum::boss_missile21, 77, fnum::boss_missile22, [] (Ent self) { qc::boss_face (self); }}, // $attack21
	{fnum::boss_missile22, 78, fnum::boss_missile23, [] (Ent) { qc::boss_missile (1.0f, glm::vec3 (100.0f, -100.0f, 200.0f)); }}, // $attack22
	{fnum::boss_missile23, 79, fnum::boss_missile1, [] (Ent self) { qc::boss_face (self); }}, // $attack23

	// orig_mon_boss.qc:135
	{fnum::boss_shocka1, 80, fnum::boss_shocka2}, // $shocka1
	{fnum::boss_shocka2, 81, fnum::boss_shocka3}, // $shocka2
	{fnum::boss_shocka3, 82, fnum::boss_shocka4}, // $shocka3
	{fnum::boss_shocka4, 83, fnum::boss_shocka5}, // $shocka4
	{fnum::boss_shocka5, 84, fnum::boss_shocka6}, // $shocka5
	{fnum::boss_shocka6, 85, fnum::boss_shocka7}, // $shocka6
	{fnum::boss_shocka7, 86, fnum::boss_shocka8}, // $shocka7
	{fnum::boss_shocka8, 87, fnum::boss_shocka9}, // $shocka8
	{fnum::boss_shocka9, 88, fnum::boss_shocka10}, // $shocka9
	{fnum::boss_shocka10, 89, fnum::boss_missile1}, // $shocka10

	// orig_mon_boss.qc:146
	{fnum::boss_shockb1, 90, fnum::boss_shockb2}, // $shockb1
	{fnum::boss_shockb2, 91, fnum::boss_shockb3}, // $shockb2
	{fnum::boss_shockb3, 92, fnum::boss_shockb4}, // $shockb3
	{fnum::boss_shockb4, 93, fnum::boss_shockb5}, // $shockb4
	{fnum::boss_shockb5, 94, fnum::boss_shockb6}, // $shockb5
	{fnum::boss_shockb6, 95, fnum::boss_shockb7}, // $shockb6
	{fnum::boss_shockb7, 90, fnum::boss_shockb8}, // $shockb1
	{fnum::boss_shockb8, 91, fnum::boss_shockb9}, // $shockb2
	{fnum::boss_shockb9, 92, fnum::boss_shockb10}, // $shockb3
	{fnum::boss_shockb10, 93, fnum::boss_missile1}, // $shockb4

	// orig_mon_boss.qc:157
	{fnum::boss_shockc1, 96, fnum::boss_shockc2}, // $shockc1
	{fnum::boss_shockc2, 97, fnum::boss_shockc3}, // $shockc2
	{fnum::boss_shockc3, 98, fnum::boss_shockc4}, // $shockc3
	{fnum::boss_shockc4, 99, fnum::boss_shockc5}, // $shockc4
	{fnum::boss_shockc5, 100, fnum::boss_shockc6}, // $shockc5
	{fnum::boss_shockc6, 101, fnum::boss_shockc7}, // $shockc6
	{fnum::boss_shockc7, 102, fnum::boss_shockc8}, // $shockc7
	{fnum::boss_shockc8, 103, fnum::boss_shockc9}, // $shockc8
	{fnum::boss_shockc9, 104, fnum::boss_shockc10}, // $shockc9
	{fnum::boss_shockc10, 105, fnum::boss_death1}, // $shockc10

	// orig_mon_boss.qc:168
	{fnum::boss_death1, 48, fnum::boss_death2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_death_wav, 1.0f, G->TRUE_); }}, // $death1
	{fnum::boss_death2, 49, fnum::boss_death3}, // $death2
	{fnum::boss_death3, 50, fnum::boss_death4}, // $death3
	{fnum::boss_death4, 51, fnum::boss_death5}, // $death4
	{fnum::boss_death5, 52, fnum::boss_death6}, // $death5
	{fnum::boss_death6, 53, fnum::boss_death7}, // $death6
	{fnum::boss_death7, 54, fnum::boss_death8}, // $death7
	{fnum::boss_death8, 55, fnum::boss_death9}, // $death8
	{fnum::boss_death9, 56, fnum::boss_death10, boss_death9_act}, // $death9
	{fnum::boss_death10, 56, fnum::boss_death10, boss_death10_act}, // $death9
};
// clang-format on
extern const game::FrameTable orig_mon_boss_frames {frames_orig_mon_boss, (int)Q_COUNTOF (frames_orig_mon_boss)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void boss_face ()
{
	float* const qg = qcvm->globals;
	qc::boss_face (game::self ());
	QCPP_DONEG ();
}
void boss_missile ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void boss_awake ()
{
	float* const qg = qcvm->globals;
	qc::boss_awake (game::self ());
	QCPP_DONEG ();
}
void monster_boss ()
{
	float* const qg = qcvm->globals;
	qc::monster_boss (game::self ());
	QCPP_DONEG ();
}
void lightning_fire ()
{
	float* const qg = qcvm->globals;
	qc::lightning_fire ();
	QCPP_DONEG ();
}
void lightning_use ()
{
	float* const qg = qcvm->globals;
	qc::lightning_use ();
	QCPP_DONEG ();
}
void event_lightning ()
{
	float* const qg = qcvm->globals;
	qc::event_lightning (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
