// ad_mon_bossfiretop.cpp -- the game code of QuakeC's ad/ad_mon_bossfiretop.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossfiretop.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int particleeffectnum = 9676;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ftop_track = 18918;
constexpr int ad_ftop_idleframe = 18919;
constexpr int ad_ftop_attackframe = 18920;
constexpr int ad_ftop_fire = 18921;
constexpr int ad_ftop_lightning = 18922;
constexpr int ad_ftop_pain = 18923;
constexpr int ad_ftop_death1 = 18924;
constexpr int ad_ftop_death2 = 18925;
constexpr int ad_ftop_death3 = 18926;
constexpr int ad_ftop_death4 = 18927;
constexpr int ad_ftop_death5 = 18928;
constexpr int ad_ftop_death6 = 18929;
constexpr int ad_ftop_death7 = 18930;
constexpr int ad_ftop_death8 = 18931;
constexpr int ad_ftop_death9 = 18932;
constexpr int ad_ftop_death10 = 18933;
constexpr int ad_ftop_death11 = 18934;
constexpr int ad_ftop_shocka1 = 18935;
constexpr int ad_ftop_shocka2 = 18936;
constexpr int ad_ftop_shocka3 = 18937;
constexpr int ad_ftop_shocka4 = 18938;
constexpr int ad_ftop_shocka5 = 18939;
constexpr int ad_ftop_shocka6 = 18940;
constexpr int ad_ftop_shocka7 = 18941;
constexpr int ad_ftop_shocka8 = 18942;
constexpr int ad_ftop_shocka9 = 18943;
constexpr int ad_ftop_shocka10 = 18944;
constexpr int ad_ftop_shockb1 = 18945;
constexpr int ad_ftop_shockb2 = 18946;
constexpr int ad_ftop_shockb3 = 18947;
constexpr int ad_ftop_shockb4 = 18948;
constexpr int ad_ftop_shockb5 = 18949;
constexpr int ad_ftop_shockb6 = 18950;
constexpr int ad_ftop_shockb7 = 18951;
constexpr int ad_ftop_shockb8 = 18952;
constexpr int ad_ftop_shockb9 = 18953;
constexpr int ad_ftop_shockb10 = 18954;
constexpr int ad_ftop_shockc1 = 18955;
constexpr int ad_ftop_shockc2 = 18956;
constexpr int ad_ftop_shockc3 = 18957;
constexpr int ad_ftop_shockc4 = 18958;
constexpr int ad_ftop_shockc5 = 18959;
constexpr int ad_ftop_shockc6 = 18960;
constexpr int ad_ftop_shockc7 = 18961;
constexpr int ad_ftop_shockc8 = 18962;
constexpr int ad_ftop_shockc9 = 18963;
constexpr int ad_ftop_shockc10 = 18964;
constexpr int ad_ftop_deathsequence = 18965;
constexpr int ad_ftop_rise1 = 18966;
constexpr int ad_ftop_rise2 = 18967;
constexpr int ad_ftop_rise3 = 18968;
constexpr int ad_ftop_rise4 = 18969;
constexpr int ad_ftop_rise5 = 18970;
constexpr int ad_ftop_rise6 = 18971;
constexpr int ad_ftop_rise7 = 18972;
constexpr int ad_ftop_rise8 = 18973;
constexpr int ad_ftop_rise9 = 18974;
constexpr int ad_ftop_rise10 = 18975;
constexpr int ad_ftop_rise11 = 18976;
constexpr int ad_ftop_rise12 = 18977;
constexpr int ad_ftop_rise13 = 18978;
constexpr int ad_ftop_rise14 = 18979;
constexpr int ad_ftop_rise15 = 18980;
constexpr int ad_ftop_rise16 = 18981;
constexpr int ad_ftop_rise17 = 18982;
constexpr int ad_ftop_wakeup = 18983;
constexpr int ad_monster_firetopboss = 18984;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_bossfiretop.qc:37
void ad_ftop_track ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_track, 3);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v0;
	// if (self.enemy == world) {
	if (self->enemy == G->world)
	{
		// self.enemy = find(world, classname, "player");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// if (!self.enemy) self.enemy = world;
		if (!self->enemy)
		{
			self.set (&qfields::enemy, G->world);
		}
		// if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	if ((float)((int)E(self->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (self.enemy.health < 1) self.enemy = world;
	}
	else if (E(self->enemy)->health < 1.0f)
	{
		self.set (&qfields::enemy, G->world);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_particle_debuff(self.origin+v_forward*32, 96, rint(10+random()*40), ad_PARTICLE_BURST_FIRE);
	v0 = self->origin + (G->v_forward * 32.0f);
	t0 = QI(qbi::random() * 40.0f);
	F(OFS_RETURN) = qbi::rint(10.0f + QF(t0));
	qc::ad_particle_debuff(v0, 96.0f, F(OFS_RETURN), G->FL_MONSTER_);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.enemy == world) {
	if (self->enemy == G->world)
	{
		// if (self.state == ad_FTOP_ATTACK) self.ad_walkframe = 0;
		if (self->state == G->VR_ATT_DAGGER_)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.think = self.ad_th_stand;
		self.set (&qfields::think, self->ad_th_stand);
		// };
		return;
	}
	// if (self.state == ad_FTOP_IDLE) self.ad_walkframe = 0;
	if (self->state == G->TRUE_)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// self.think = self.ad_th_run;
	self.set (&qfields::think, self->ad_th_run);
	// };
}

// ad/ad_mon_bossfiretop.qc:72
void ad_ftop_idleframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_idleframe, 3);
	const Ent self = game::self ();
	// if (self.deadflag > ad_DEAD_NO) return;
	if (self->deadflag > G->cVR_OffHand)
	{
		return;
	}
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// self.takedamage = ad_DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.state = ad_FTOP_IDLE;
	self.set (&qfields::state, G->TRUE_);
	// self.frame = $walk1 + self.ad_walkframe;
	self.set (&qfields::frame, 17.0f + self->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 30) self.ad_walkframe = 0;
	if (self->ad_walkframe > 30.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// ad_ftop_track();
	qc::ad_ftop_track();
	// };
}

// ad/ad_mon_bossfiretop.qc:94
void ad_ftop_attackframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_attackframe, 3);
	const Ent self = game::self ();
	// if (self.deadflag > ad_DEAD_NO) return;
	if (self->deadflag > G->cVR_OffHand)
	{
		return;
	}
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// if (self.ad_pain_finished < time) self.takedamage = ad_DAMAGE_YES;
	if (self->ad_pain_finished < G->time)
	{
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// self.state = ad_FTOP_ATTACK;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.frame = $attack1 + self.ad_walkframe;
	self.set (&qfields::frame, 57.0f + self->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 22) self.ad_walkframe = 0;
	if (self->ad_walkframe > 22.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// if (self.ad_walkframe == 8) ad_ftop_fire('100 50 250');
	if (self->ad_walkframe == 8.0f)
	{
		qc::ad_ftop_fire(glm::vec3(100.0f, 50.0f, 250.0f));
		// else if (self.ad_walkframe == 19) ad_ftop_fire('100 -50 250');
	}
	else if (self->ad_walkframe == 19.0f)
	{
		qc::ad_ftop_fire(glm::vec3(100.0f, -50.0f, 250.0f));
	}
	// ad_ftop_track();
	qc::ad_ftop_track();
	// if (self.enemy) ad_ai_face();
	if (self->enemy)
	{
		qc::ad_ai_face();
	}
	// };
}

// ad/ad_mon_bossfiretop.qc:122
void ad_ftop_fire (glm::vec3 ad_orgofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_fire, 2);
	const Ent self = game::self ();
	float ad_projlen;
	glm::vec3 ad_offang, ad_org, ad_vec, ad_dir, ad_mdest, ad_avel, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.deadflag > ad_DEAD_NO) return;
	if (self->deadflag > G->cVR_OffHand)
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "chthon/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69985, "chthon/attack1.wav"), 1.0f, G->TRUE_);
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = QBUILTINV(qb::vectoangles, E(self->enemy)->origin - self->origin);
	// makevectors (ad_offang);
	QBUILTIN(qb::makevectors, ad_offang);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// self.ad_attack_speed = ad_SPEED_LAVABALL + (ad_skill*ad_SPEED_LAVASKILL);
	self.set (&qfields::ad_attack_speed, G->VR_THROW_MISSILE_SPEED_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
	// if (ad_skill > ad_SKILL_NORMAL) {
	if (G->ad_skill > G->TRUE_)
	{
		// ad_projlen = vlen(self.enemy.origin - ad_org) / self.ad_attack_speed;
		ad_projlen = qbi::vlen(E(self->enemy)->origin - ad_org) / self->ad_attack_speed;
		// ad_vec = self.enemy.velocity;
		ad_vec = E(self->enemy)->velocity;
		// ad_vec_z = 0;
		ad_vec.z = 0.0f;
		// ad_mdest = self.enemy.origin + ad_projlen * ad_vec;
		ad_mdest = E(self->enemy)->origin + (ad_projlen * ad_vec);
		// else ad_mdest = self.enemy.origin;
	}
	else
	{
		ad_mdest = E(self->enemy)->origin;
		// ad_dir = normalize (ad_mdest - ad_org);
	}
	ad_dir = qbi::normalize(ad_mdest - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_FIRETOP, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_FIRETOP, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossfiretop.qc:156
void ad_ftop_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_lightning, 2);
	const Ent self = game::self ();
	glm::vec3 v0, v1;
	// if (!self.ad_movetarget2) return;
	if (!self->ad_movetarget2)
	{
		return;
	}
	// if (!self.ad_movetarget3) return;
	if (!self->ad_movetarget3)
	{
		return;
	}
	// self.pos1 = self.ad_movetarget2.origin;
	v0 = E(self->ad_movetarget2)->origin;
	self.set (&qfields::pos1, v0);
	// self.pos2 = self.ad_movetarget3.origin;
	v0 = E(self->ad_movetarget3)->origin;
	self.set (&qfields::pos2, v0);
	// self.pos2 = self.pos2 - normalize(self.pos2 - self.pos1) * 100;
	v0 = self->pos2;
	v1 = qbi::normalize(self->pos2 - self->pos1) * 100.0f;
	self.set (&qfields::pos2, v0 - v1);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING3);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, self.pos1_x);
	qc::WriteCoord(G->cVR_OffHand, self->pos1.x);
	// WriteCoord (ad_MSG_BROADCAST, self.pos1_y);
	qc::WriteCoord(G->cVR_OffHand, self->pos1.y);
	// WriteCoord (ad_MSG_BROADCAST, self.pos1_z);
	qc::WriteCoord(G->cVR_OffHand, self->pos1.z);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_x);
	qc::WriteCoord(G->cVR_OffHand, self->pos2.x);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_y);
	qc::WriteCoord(G->cVR_OffHand, self->pos2.y);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_z);
	qc::WriteCoord(G->cVR_OffHand, self->pos2.z);
	// };
}

// ad/ad_mon_bossfiretop.qc:179
void ad_ftop_pain (int, int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_pain, 6);
	const Ent self = game::self ();
	// self.ad_pain_finished = time + 3;
	self.set (&qfields::ad_pain_finished, G->time + 3.0f);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// };
}

// ad/ad_mon_bossfiretop.qc:186
void ad_ftop_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death1, 2);
	const Ent self = game::self ();
	// void() ad_ftop_death1 = [$death1, ad_ftop_death2] {
	QCPP_STATE(48.0f, G->ad_ftop_death2);
	// ad_ftop_lightning();
	qc::ad_ftop_lightning();
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_death_sound.bits ()), 1.0f, G->TRUE_);
	// if (self.noise3 != "") ad_trigger_strs(self.noise3, self);
	if (QI(QCPP_SNE(self->noise3, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(self->noise3.bits ()), G->self.ofs ());
	}
	// };
}

// ad/ad_mon_bossfiretop.qc:191
void ad_ftop_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death2, 2);
	// void() ad_ftop_death2 = [$death2, ad_ftop_death3] {ad_ftop_lightning();};
	QCPP_STATE(49.0f, G->ad_ftop_death3);
	QCPP_CALL(607166, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:192
void ad_ftop_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death3, 2);
	// void() ad_ftop_death3 = [$death3, ad_ftop_death4] {ad_ftop_lightning();};
	QCPP_STATE(50.0f, G->ad_ftop_death4);
	QCPP_CALL(607169, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:193
void ad_ftop_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death4, 2);
	// void() ad_ftop_death4 = [$death4, ad_ftop_death5] {};
	QCPP_STATE(51.0f, G->ad_ftop_death5);
}

// ad/ad_mon_bossfiretop.qc:194
void ad_ftop_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death5, 2);
	// void() ad_ftop_death5 = [$death5, ad_ftop_death6] {};
	QCPP_STATE(52.0f, G->ad_ftop_death6);
}

// ad/ad_mon_bossfiretop.qc:195
void ad_ftop_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death6, 2);
	// void() ad_ftop_death6 = [$death6, ad_ftop_death7] {};
	QCPP_STATE(53.0f, G->ad_ftop_death7);
}

// ad/ad_mon_bossfiretop.qc:196
void ad_ftop_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death7, 2);
	// void() ad_ftop_death7 = [$death7, ad_ftop_death8] {};
	QCPP_STATE(54.0f, G->ad_ftop_death8);
}

// ad/ad_mon_bossfiretop.qc:197
void ad_ftop_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death8, 2);
	// void() ad_ftop_death8 = [$death8, ad_ftop_death9] {};
	QCPP_STATE(55.0f, G->ad_ftop_death9);
}

// ad/ad_mon_bossfiretop.qc:198
void ad_ftop_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death9, 7);
	const Ent self = game::self ();
	// void() ad_ftop_death9 = [$death9, ad_ftop_death10] {
	QCPP_STATE(56.0f, G->ad_ftop_death10);
	// sound (self, ad_CHAN_BODY, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69986, "chthon/lavasplash.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(607187, 5, qct::sound);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->SVC_TEMPENTITY_;
	QCPP_CALL(607190, 2, qct::WriteByte);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->MOVETYPE_BOUNCE_;
	QCPP_CALL(607193, 2, qct::WriteByte);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	F(OFS_PARM1) = self->origin.x;
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(607196, 2, qct::WriteCoord);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	F(OFS_PARM1) = self->origin.y;
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(607199, 2, qct::WriteCoord);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	F(OFS_PARM1) = self->origin.z;
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(607202, 2, qct::WriteCoord);
	// };
}

// ad/ad_mon_bossfiretop.qc:206
void ad_ftop_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death10, 5);
	const Ent self = game::self ();
	// void() ad_ftop_death10 = [$death9, ad_ftop_death11] {
	QCPP_STATE(56.0f, G->ad_ftop_death11);
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
	// self.health = -1;
	self.set (&qfields::health, -1.0f);
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self.ofs ());
	// };
}

// ad/ad_mon_bossfiretop.qc:212
void ad_ftop_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death11, 2);
	// void() ad_ftop_death11 = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(607215, 1, 14); // remove
}

// ad/ad_mon_bossfiretop.qc:215
void ad_ftop_shocka1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka1, 2);
	// void() ad_ftop_shocka1 =[ $shocka1, ad_ftop_shocka2 ] {ad_ftop_lightning();};
	QCPP_STATE(80.0f, G->ad_ftop_shocka2);
	QCPP_CALL(607218, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:216
void ad_ftop_shocka2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka2, 2);
	// void() ad_ftop_shocka2 =[ $shocka2, ad_ftop_shocka3 ] {ad_ftop_lightning();};
	QCPP_STATE(81.0f, G->ad_ftop_shocka3);
	QCPP_CALL(607221, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:217
void ad_ftop_shocka3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka3, 2);
	// void() ad_ftop_shocka3 =[ $shocka3, ad_ftop_shocka4 ] {ad_ftop_lightning();};
	QCPP_STATE(82.0f, G->ad_ftop_shocka4);
	QCPP_CALL(607224, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:218
void ad_ftop_shocka4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka4, 2);
	// void() ad_ftop_shocka4 =[ $shocka4, ad_ftop_shocka5 ] {ad_ftop_lightning();};
	QCPP_STATE(83.0f, G->ad_ftop_shocka5);
	QCPP_CALL(607227, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:219
void ad_ftop_shocka5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka5, 2);
	// void() ad_ftop_shocka5 =[ $shocka5, ad_ftop_shocka6 ] {ad_ftop_lightning();};
	QCPP_STATE(84.0f, G->ad_ftop_shocka6);
	QCPP_CALL(607230, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:220
void ad_ftop_shocka6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka6, 2);
	// void() ad_ftop_shocka6 =[ $shocka6, ad_ftop_shocka7 ] {ad_ftop_lightning();};
	QCPP_STATE(85.0f, G->ad_ftop_shocka7);
	QCPP_CALL(607233, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:221
void ad_ftop_shocka7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka7, 2);
	// void() ad_ftop_shocka7 =[ $shocka7, ad_ftop_shocka8 ] {ad_ftop_lightning();};
	QCPP_STATE(86.0f, G->ad_ftop_shocka8);
	QCPP_CALL(607236, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:222
void ad_ftop_shocka8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka8, 2);
	// void() ad_ftop_shocka8 =[ $shocka8, ad_ftop_shocka9 ] {ad_ftop_lightning();};
	QCPP_STATE(87.0f, G->ad_ftop_shocka9);
	QCPP_CALL(607239, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:223
void ad_ftop_shocka9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka9, 2);
	// void() ad_ftop_shocka9 =[ $shocka9, ad_ftop_shocka10 ] {ad_ftop_lightning();};
	QCPP_STATE(88.0f, G->ad_ftop_shocka10);
	QCPP_CALL(607242, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:224
void ad_ftop_shocka10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shocka10, 2);
	const Ent self = game::self ();
	// void() ad_ftop_shocka10 =[ $shocka10, ad_ftop_death1 ] {ad_ftop_lightning();
	QCPP_STATE(89.0f, G->ad_ftop_death1);
	qc::ad_ftop_lightning();
	// if (self.ad_attack_finished > time) self.think = ad_ftop_shocka1;};
	if (self->ad_attack_finished > G->time)
	{
		self.set (&qfields::think, G->ad_ftop_shocka1);
	}
}

// ad/ad_mon_bossfiretop.qc:228
void ad_ftop_shockb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb1, 2);
	// void() ad_ftop_shockb1 =[ $shockb1, ad_ftop_shockb2 ] {ad_ftop_lightning();};
	QCPP_STATE(90.0f, G->ad_ftop_shockb2);
	QCPP_CALL(607253, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:229
void ad_ftop_shockb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb2, 2);
	// void() ad_ftop_shockb2 =[ $shockb2, ad_ftop_shockb3 ] {ad_ftop_lightning();};
	QCPP_STATE(91.0f, G->ad_ftop_shockb3);
	QCPP_CALL(607256, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:230
void ad_ftop_shockb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb3, 2);
	// void() ad_ftop_shockb3 =[ $shockb3, ad_ftop_shockb4 ] {ad_ftop_lightning();};
	QCPP_STATE(92.0f, G->ad_ftop_shockb4);
	QCPP_CALL(607259, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:231
void ad_ftop_shockb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb4, 2);
	// void() ad_ftop_shockb4 =[ $shockb4, ad_ftop_shockb5 ] {ad_ftop_lightning();};
	QCPP_STATE(93.0f, G->ad_ftop_shockb5);
	QCPP_CALL(607262, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:232
void ad_ftop_shockb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb5, 2);
	// void() ad_ftop_shockb5 =[ $shockb5, ad_ftop_shockb6 ] {ad_ftop_lightning();};
	QCPP_STATE(94.0f, G->ad_ftop_shockb6);
	QCPP_CALL(607265, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:233
void ad_ftop_shockb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb6, 2);
	// void() ad_ftop_shockb6 =[ $shockb6, ad_ftop_shockb7 ] {ad_ftop_lightning();};
	QCPP_STATE(95.0f, G->ad_ftop_shockb7);
	QCPP_CALL(607268, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:234
void ad_ftop_shockb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb7, 2);
	// void() ad_ftop_shockb7 =[ $shockb1, ad_ftop_shockb8 ] {ad_ftop_lightning();};
	QCPP_STATE(90.0f, G->ad_ftop_shockb8);
	QCPP_CALL(607271, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:235
void ad_ftop_shockb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb8, 2);
	// void() ad_ftop_shockb8 =[ $shockb2, ad_ftop_shockb9 ] {ad_ftop_lightning();};
	QCPP_STATE(91.0f, G->ad_ftop_shockb9);
	QCPP_CALL(607274, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:236
void ad_ftop_shockb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb9, 2);
	// void() ad_ftop_shockb9 =[ $shockb3, ad_ftop_shockb10 ] {ad_ftop_lightning();};
	QCPP_STATE(92.0f, G->ad_ftop_shockb10);
	QCPP_CALL(607277, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:237
void ad_ftop_shockb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockb10, 2);
	const Ent self = game::self ();
	// void() ad_ftop_shockb10 =[ $shockb4, ad_ftop_death1 ] {ad_ftop_lightning();
	QCPP_STATE(93.0f, G->ad_ftop_death1);
	qc::ad_ftop_lightning();
	// if (self.ad_attack_finished > time) self.think = ad_ftop_shockb1;};
	if (self->ad_attack_finished > G->time)
	{
		self.set (&qfields::think, G->ad_ftop_shockb1);
	}
}

// ad/ad_mon_bossfiretop.qc:241
void ad_ftop_shockc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc1, 2);
	// void() ad_ftop_shockc1 =[ $shockc1, ad_ftop_shockc2 ] {ad_ftop_lightning();};
	QCPP_STATE(96.0f, G->ad_ftop_shockc2);
	QCPP_CALL(607288, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:242
void ad_ftop_shockc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc2, 2);
	// void() ad_ftop_shockc2 =[ $shockc2, ad_ftop_shockc3 ] {ad_ftop_lightning();};
	QCPP_STATE(97.0f, G->ad_ftop_shockc3);
	QCPP_CALL(607291, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:243
void ad_ftop_shockc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc3, 2);
	// void() ad_ftop_shockc3 =[ $shockc3, ad_ftop_shockc4 ] {ad_ftop_lightning();};
	QCPP_STATE(98.0f, G->ad_ftop_shockc4);
	QCPP_CALL(607294, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:244
void ad_ftop_shockc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc4, 2);
	// void() ad_ftop_shockc4 =[ $shockc4, ad_ftop_shockc5 ] {ad_ftop_lightning();};
	QCPP_STATE(99.0f, G->ad_ftop_shockc5);
	QCPP_CALL(607297, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:245
void ad_ftop_shockc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc5, 2);
	// void() ad_ftop_shockc5 =[ $shockc5, ad_ftop_shockc6 ] {ad_ftop_lightning();};
	QCPP_STATE(100.0f, G->ad_ftop_shockc6);
	QCPP_CALL(607300, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:246
void ad_ftop_shockc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc6, 2);
	// void() ad_ftop_shockc6 =[ $shockc6, ad_ftop_shockc7 ] {ad_ftop_lightning();};
	QCPP_STATE(101.0f, G->ad_ftop_shockc7);
	QCPP_CALL(607303, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:247
void ad_ftop_shockc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc7, 2);
	// void() ad_ftop_shockc7 =[ $shockc7, ad_ftop_shockc8 ] {ad_ftop_lightning();};
	QCPP_STATE(102.0f, G->ad_ftop_shockc8);
	QCPP_CALL(607306, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:248
void ad_ftop_shockc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc8, 2);
	// void() ad_ftop_shockc8 =[ $shockc8, ad_ftop_shockc9 ] {ad_ftop_lightning();};
	QCPP_STATE(103.0f, G->ad_ftop_shockc9);
	QCPP_CALL(607309, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:249
void ad_ftop_shockc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc9, 2);
	// void() ad_ftop_shockc9 =[ $shockc9, ad_ftop_shockc10 ] {ad_ftop_lightning();};
	QCPP_STATE(104.0f, G->ad_ftop_shockc10);
	QCPP_CALL(607312, 0, qct::ad_ftop_lightning);
}

// ad/ad_mon_bossfiretop.qc:250
void ad_ftop_shockc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_shockc10, 2);
	const Ent self = game::self ();
	// void() ad_ftop_shockc10 =[ $shockc10, ad_ftop_death1 ] {ad_ftop_lightning();
	QCPP_STATE(105.0f, G->ad_ftop_death1);
	qc::ad_ftop_lightning();
	// if (self.ad_attack_finished > time) self.think = ad_ftop_shockc1;};
	if (self->ad_attack_finished > G->time)
	{
		self.set (&qfields::think, G->ad_ftop_shockc1);
	}
}

// ad/ad_mon_bossfiretop.qc:255
void ad_ftop_deathsequence ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_deathsequence, 11);
	const Ent self = game::self ();
	// self.use = ad_SUB_Null;
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.deadflag = ad_DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// if (self.noise1 != "")
	if (QI(QCPP_SNE(self->noise1, QSTR(53425, ""))))
	{
		// self.ad_movetarget2 = find(world, targetname, self.noise1);
		QBUILTIN(qb::find, G->world, fld::targetname, self->noise1.bits ());
		self.set (&qfields::ad_movetarget2, Ent (I(OFS_RETURN)));
	}
	// if (self.noise2 != "")
	if (QI(QCPP_SNE(self->noise2, QSTR(53425, ""))))
	{
		// self.ad_movetarget3 = find(world, targetname, self.noise2);
		QBUILTIN(qb::find, G->world, fld::targetname, self->noise2.bits ());
		self.set (&qfields::ad_movetarget3, Ent (I(OFS_RETURN)));
	}
	// sound (self, ad_CHAN_WEAPON, "misc/power.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55499, "misc/power.wav"), 1.0f, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
	// self.ad_attack_finished = time + 1.5;
	self.set (&qfields::ad_attack_finished, G->time + 1.5f);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip < 0.3) ad_ftop_shocka1();
	if (self->lip < 0.300000012f)
	{
		qc::ad_ftop_shocka1();
		// };
		return;
	}
	// else if (self.lip < 0.6) ad_ftop_shockb1();
	if (self->lip < 0.600000024f)
	{
		qc::ad_ftop_shockb1();
		// };
		return;
	}
	// else ad_ftop_shockc1();
	qc::ad_ftop_shockc1();
	// };
}

// ad/ad_mon_bossfiretop.qc:278
void ad_ftop_rise1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise1, 7);
	// void() ad_ftop_rise1 =[ $rise1, ad_ftop_rise2 ] {
	QCPP_STATE(0.0f, G->ad_ftop_rise2);
	// sound (self, ad_CHAN_WEAPON, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(69986, "chthon/lavasplash.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(607384, 5, qct::sound);
}

// ad/ad_mon_bossfiretop.qc:280
void ad_ftop_rise2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise2, 7);
	const Ent self = game::self ();
	// void() ad_ftop_rise2 =[ $rise2, ad_ftop_rise3 ] {
	QCPP_STATE(1.0f, G->ad_ftop_rise3);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F(OFS_PARM2) = self->ad_sight_sound.bits ();
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(607392, 5, qct::sound);
}

// ad/ad_mon_bossfiretop.qc:282
void ad_ftop_rise3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise3, 2);
	// void() ad_ftop_rise3 =[ $rise3, ad_ftop_rise4 ] {};
	QCPP_STATE(2.0f, G->ad_ftop_rise4);
}

// ad/ad_mon_bossfiretop.qc:283
void ad_ftop_rise4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise4, 2);
	// void() ad_ftop_rise4 =[ $rise4, ad_ftop_rise5 ] {};
	QCPP_STATE(3.0f, G->ad_ftop_rise5);
}

// ad/ad_mon_bossfiretop.qc:284
void ad_ftop_rise5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise5, 2);
	// void() ad_ftop_rise5 =[ $rise5, ad_ftop_rise6 ] {};
	QCPP_STATE(4.0f, G->ad_ftop_rise6);
}

// ad/ad_mon_bossfiretop.qc:285
void ad_ftop_rise6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise6, 2);
	// void() ad_ftop_rise6 =[ $rise6, ad_ftop_rise7 ] {};
	QCPP_STATE(5.0f, G->ad_ftop_rise7);
}

// ad/ad_mon_bossfiretop.qc:286
void ad_ftop_rise7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise7, 2);
	// void() ad_ftop_rise7 =[ $rise7, ad_ftop_rise8 ] {};
	QCPP_STATE(6.0f, G->ad_ftop_rise8);
}

// ad/ad_mon_bossfiretop.qc:287
void ad_ftop_rise8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise8, 2);
	// void() ad_ftop_rise8 =[ $rise8, ad_ftop_rise9 ] {};
	QCPP_STATE(7.0f, G->ad_ftop_rise9);
}

// ad/ad_mon_bossfiretop.qc:288
void ad_ftop_rise9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise9, 2);
	// void() ad_ftop_rise9 =[ $rise9, ad_ftop_rise10 ] {};
	QCPP_STATE(8.0f, G->ad_ftop_rise10);
}

// ad/ad_mon_bossfiretop.qc:289
void ad_ftop_rise10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise10, 2);
	// void() ad_ftop_rise10 =[ $rise10, ad_ftop_rise11 ] {};
	QCPP_STATE(9.0f, G->ad_ftop_rise11);
}

// ad/ad_mon_bossfiretop.qc:290
void ad_ftop_rise11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise11, 2);
	// void() ad_ftop_rise11 =[ $rise11, ad_ftop_rise12 ] {};
	QCPP_STATE(10.0f, G->ad_ftop_rise12);
}

// ad/ad_mon_bossfiretop.qc:291
void ad_ftop_rise12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise12, 2);
	// void() ad_ftop_rise12 =[ $rise12, ad_ftop_rise13 ] {};
	QCPP_STATE(11.0f, G->ad_ftop_rise13);
}

// ad/ad_mon_bossfiretop.qc:292
void ad_ftop_rise13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise13, 2);
	// void() ad_ftop_rise13 =[ $rise13, ad_ftop_rise14 ] {};
	QCPP_STATE(12.0f, G->ad_ftop_rise14);
}

// ad/ad_mon_bossfiretop.qc:293
void ad_ftop_rise14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise14, 2);
	// void() ad_ftop_rise14 =[ $rise14, ad_ftop_rise15 ] {};
	QCPP_STATE(13.0f, G->ad_ftop_rise15);
}

// ad/ad_mon_bossfiretop.qc:294
void ad_ftop_rise15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise15, 2);
	// void() ad_ftop_rise15 =[ $rise15, ad_ftop_rise16 ] {};
	QCPP_STATE(14.0f, G->ad_ftop_rise16);
}

// ad/ad_mon_bossfiretop.qc:295
void ad_ftop_rise16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise16, 2);
	// void() ad_ftop_rise16 =[ $rise16, ad_ftop_rise17 ] {};
	QCPP_STATE(15.0f, G->ad_ftop_rise17);
}

// ad/ad_mon_bossfiretop.qc:296
void ad_ftop_rise17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_rise17, 14);
	const Ent self = game::self ();
	// void() ad_ftop_rise17 =[ $rise17, ad_ftop_idleframe ] {
	QCPP_STATE(16.0f, G->ad_ftop_idleframe);
	// self.state = ad_FTOP_IDLE;
	self.set (&qfields::state, G->TRUE_);
	// self.takedamage = ad_DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.ad_th_stand = ad_ftop_idleframe;
	self.set (&qfields::ad_th_stand, G->ad_ftop_idleframe);
	// self.ad_th_run = ad_ftop_attackframe;
	self.set (&qfields::ad_th_run, G->ad_ftop_attackframe);
	// self.ad_th_pain = ad_ftop_pain;
	self.set (&qfields::ad_th_pain, G->ad_ftop_pain);
	// self.ad_th_die = ad_ftop_deathsequence;
	self.set (&qfields::ad_th_die, G->ad_ftop_deathsequence);
	// };
}

// ad/ad_mon_bossfiretop.qc:307
void ad_ftop_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_wakeup, 13);
	const Ent self = game::self ();
	// self.skin = 1;  // Dark lava skin
	self.set (&qfields::skin, 1.0f);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.enemy = ad_activator;   // Setup trigger enemy
	self.set (&qfields::enemy, G->ad_activator);
	// self.use = ad_ftop_deathsequence; // Final death trigger event
	self.set (&qfields::use, G->ad_ftop_deathsequence);
	// if (ad_ext_dppart) self.ad_traileffectnum = particleeffectnum("TR_BOSSCHTHON");
	if (G->ad_ext_dppart != 0.0f)
	{
		QBUILTIN(qb::particleeffectnum, QSTR(69998, "TR_BOSSCHTHON"));
		self.set (&qfields::ad_traileffectnum, F(OFS_RETURN));
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	qc::WriteByte(G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, self->origin.z);
	// ad_ftop_rise1 ();
	qc::ad_ftop_rise1();
	// };
}

// ad/ad_mon_bossfiretop.qc:335
void ad_monster_firetopboss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_firetopboss, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bosschthon.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69988, "progs/mon_bosschthon.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (ad_MODEL_PROJ_LAVA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LAVA);
	// precache_sound ("chthon/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69985, "chthon/attack1.wav"));
	// precache_sound ("weapons/rocket1i.wav");
	QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
	// precache_sound ("misc/power.wav");
	QBUILTIN(qb::precache_sound, QSTR(55499, "misc/power.wav"));
	// self.ad_pain_sound = "chthon/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69989, "chthon/pain1.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// self.ad_death_sound = "chthon/death1.wav";
	self.set (&qfields::ad_death_sound, game::Str (QSTR(69990, "chthon/death1.wav")));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// self.ad_sight_sound = "chthon/sight1.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69991, "chthon/sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// precache_sound ("chthon/lavasplash.wav");
	QBUILTIN(qb::precache_sound, QSTR(69986, "chthon/lavasplash.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-128 -128 -24';  // has own entity setup
	self.set (&qfields::ad_bbmins, glm::vec3(-128.0f, -128.0f, -24.0f));
	// self.ad_bbmaxs = '128 128 256';
	self.set (&qfields::ad_bbmaxs, glm::vec3(128.0f, 128.0f, 256.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was destroyed by the Firetop Guardian\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(70224, " was destroyed by the Firetop Guardian\n")));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self.ofs ());
	// self.health = self.max_health = ad_MEGADEATH;
	self.set (&qfields::max_health, G->ad_MEGADEATH);
	self.set (&qfields::health, G->ad_MEGADEATH);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_classtype = ad_CT_MONFIRETOP;
	self.set (&qfields::ad_classtype, G->ad_CT_MONFIRETOP);
	// self.ad_classgroup = ad_CG_BOSS;
	self.set (&qfields::ad_classgroup, G->ad_CG_BOSS);
	// self.ad_infightextra = 8;
	self.set (&qfields::ad_infightextra, 8.0f);
	// self.ad_pain_ignore = 1;
	self.set (&qfields::ad_pain_ignore, 1.0f);
	// self.yaw_speed = 20;   // Fast turner
	self.set (&qfields::yaw_speed, 20.0f);
	// self.deadflag = ad_DEAD_NO;
	self.set (&qfields::deadflag, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0.9;
	self.set (&qfields::ad_resist_cells, 0.899999976f);
	self.set (&qfields::ad_resist_rockets, 0.899999976f);
	// self.ad_reflectnails = self.ad_bouncegrenade = ad_TRUE;
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = ad_ftop_wakeup;
	self.set (&qfields::use, G->ad_ftop_wakeup);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ftop_track ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_track ();
	QCPP_DONEG();
}
void ad_ftop_idleframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_idleframe ();
	QCPP_DONEG();
}
void ad_ftop_attackframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_attackframe ();
	QCPP_DONEG();
}
void ad_ftop_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_fire (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ftop_lightning ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_lightning ();
	QCPP_DONEG();
}
void ad_ftop_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_ftop_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death1 ();
	QCPP_DONEG();
}
void ad_ftop_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death2 ();
	QCPP_DONEG();
}
void ad_ftop_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death3 ();
	QCPP_DONEG();
}
void ad_ftop_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death4 ();
	QCPP_DONEG();
}
void ad_ftop_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death5 ();
	QCPP_DONEG();
}
void ad_ftop_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death6 ();
	QCPP_DONEG();
}
void ad_ftop_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death7 ();
	QCPP_DONEG();
}
void ad_ftop_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death8 ();
	QCPP_DONEG();
}
void ad_ftop_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death9 ();
	QCPP_DONEG();
}
void ad_ftop_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death10 ();
	QCPP_DONEG();
}
void ad_ftop_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death11 ();
	QCPP_DONEG();
}
void ad_ftop_shocka1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka1 ();
	QCPP_DONEG();
}
void ad_ftop_shocka2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka2 ();
	QCPP_DONEG();
}
void ad_ftop_shocka3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka3 ();
	QCPP_DONEG();
}
void ad_ftop_shocka4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka4 ();
	QCPP_DONEG();
}
void ad_ftop_shocka5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka5 ();
	QCPP_DONEG();
}
void ad_ftop_shocka6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka6 ();
	QCPP_DONEG();
}
void ad_ftop_shocka7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka7 ();
	QCPP_DONEG();
}
void ad_ftop_shocka8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka8 ();
	QCPP_DONEG();
}
void ad_ftop_shocka9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka9 ();
	QCPP_DONEG();
}
void ad_ftop_shocka10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka10 ();
	QCPP_DONEG();
}
void ad_ftop_shockb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb1 ();
	QCPP_DONEG();
}
void ad_ftop_shockb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb2 ();
	QCPP_DONEG();
}
void ad_ftop_shockb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb3 ();
	QCPP_DONEG();
}
void ad_ftop_shockb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb4 ();
	QCPP_DONEG();
}
void ad_ftop_shockb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb5 ();
	QCPP_DONEG();
}
void ad_ftop_shockb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb6 ();
	QCPP_DONEG();
}
void ad_ftop_shockb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb7 ();
	QCPP_DONEG();
}
void ad_ftop_shockb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb8 ();
	QCPP_DONEG();
}
void ad_ftop_shockb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb9 ();
	QCPP_DONEG();
}
void ad_ftop_shockb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb10 ();
	QCPP_DONEG();
}
void ad_ftop_shockc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc1 ();
	QCPP_DONEG();
}
void ad_ftop_shockc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc2 ();
	QCPP_DONEG();
}
void ad_ftop_shockc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc3 ();
	QCPP_DONEG();
}
void ad_ftop_shockc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc4 ();
	QCPP_DONEG();
}
void ad_ftop_shockc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc5 ();
	QCPP_DONEG();
}
void ad_ftop_shockc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc6 ();
	QCPP_DONEG();
}
void ad_ftop_shockc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc7 ();
	QCPP_DONEG();
}
void ad_ftop_shockc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc8 ();
	QCPP_DONEG();
}
void ad_ftop_shockc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc9 ();
	QCPP_DONEG();
}
void ad_ftop_shockc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc10 ();
	QCPP_DONEG();
}
void ad_ftop_deathsequence ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_deathsequence ();
	QCPP_DONEG();
}
void ad_ftop_rise1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise1 ();
	QCPP_DONEG();
}
void ad_ftop_rise2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise2 ();
	QCPP_DONEG();
}
void ad_ftop_rise3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise3 ();
	QCPP_DONEG();
}
void ad_ftop_rise4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise4 ();
	QCPP_DONEG();
}
void ad_ftop_rise5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise5 ();
	QCPP_DONEG();
}
void ad_ftop_rise6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise6 ();
	QCPP_DONEG();
}
void ad_ftop_rise7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise7 ();
	QCPP_DONEG();
}
void ad_ftop_rise8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise8 ();
	QCPP_DONEG();
}
void ad_ftop_rise9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise9 ();
	QCPP_DONEG();
}
void ad_ftop_rise10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise10 ();
	QCPP_DONEG();
}
void ad_ftop_rise11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise11 ();
	QCPP_DONEG();
}
void ad_ftop_rise12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise12 ();
	QCPP_DONEG();
}
void ad_ftop_rise13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise13 ();
	QCPP_DONEG();
}
void ad_ftop_rise14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise14 ();
	QCPP_DONEG();
}
void ad_ftop_rise15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise15 ();
	QCPP_DONEG();
}
void ad_ftop_rise16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise16 ();
	QCPP_DONEG();
}
void ad_ftop_rise17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise17 ();
	QCPP_DONEG();
}
void ad_ftop_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_wakeup ();
	QCPP_DONEG();
}
void ad_monster_firetopboss ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_firetopboss ();
	QCPP_DONEG();
}
} // namespace qct
