// orig_mon_boss.cpp -- the game code of QuakeC's orig_mon_boss.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_boss.qc:38
void boss_face (Ent self)
{
	QCPP_FN (boss_face);
	if ((E (self->enemy)->health <= 0.0f) || (qbi::random () < 0.0199999996f))
	{
		self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, QS ("player")));
		if (!self->enemy)
		{
			self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, QS ("player")));
		}
	}
	float selectedGate = self->vr_ai_gate;
	int selectedTarget = self->vr_ai_target.ofs ();
	if (!qc::visible (self, self->enemy) && (selectedGate > 0.0f) && (selectedTarget == self->enemy.ofs ()))
	{
		// Retain the route so the firing-frame check cancels a closed gate.
		self.set (&qfields::vr_ai_gate, selectedGate);
	}
	qc::ai_face (self);
}

// orig_mon_boss.qc:178
static void boss_death9_act (Ent self)
{
	QCPP_VM ();
	// void() boss_death9 = [$death9, boss_death10]
	qc::sound (self, qk::CHAN_BODY, QS ("boss1/out1.wav"), 1.0f, qk::ATTN_NORM);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LAVASPLASH);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
}

// orig_mon_boss.qc:186
static void boss_death10_act (Ent self)
{
	QCPP_VM ();
	// void() boss_death10 = [$death9, boss_death10]
	G->killed_monsters = G->killed_monsters + 1.0f;
	// FIXME: reliable broadcast
	qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
	if (qc::CU_Rules () != 0.0f)
	{
		G->activator = qc::VR_CU_PlayerBehind (self);
	}
	qc::SUB_UseTargets ();
	bi::remove (G->self);
}

// orig_mon_boss.qc:195
void boss_missile (float r, glm::vec3 p)
{
	QCPP_FN (boss_missile);
	const Ent self = game::self ();
	float vel;
	glm::vec3 vec, d;
	if (r == 0.0f)
	{
		vel = 450.0f + (qbi::random () * 150.0f);
	}
	else
	{
		vel = 100.0f + (qbi::random () * 150.0f);
	}
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	glm::vec3 offang = bi::vectoangles (QV (OFS_RETURN) - self->origin);
	bi::makevectors (offang);
	glm::vec3 org = ((self->origin + (p.x * G->v_forward)) + (p.y * G->v_right)) + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	if (!QI (qc::VR_AI_ShotReady (self, org)))
	{
		return;
	}
	if (G->skill > 1.0f)
	{
		if (r == 0.0f)
		{
			float t = qbi::vlen (qc::VR_AI_Origin (self, self->enemy) - org) / vel;
			vec = qc::VR_AI_Vector (self, E (self->enemy)->velocity);
			vec.z = 0.0f;
			d = qc::VR_AI_Origin (self, self->enemy) + (t * vec);
		}
		else
		{
			d = qc::VR_AI_Origin (self, self->enemy);
		}
	}
	else
	{
		d = qc::VR_AI_Origin (self, self->enemy);
	}
	vec = qbi::normalize (d - org);
	int newmis = qc::launch_spike (org, vec).ofs ();
	bi::setmodel (Ent (newmis), QS ("progs/lavaball.mdl"));
	Ent (newmis).set (&qfields::avelocity, glm::vec3 (200.0f, 100.0f, 300.0f));
	bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	Ent (newmis).set (&qfields::velocity, vec * vel);
	if (r == 1.0f)
	{
		QSETF (newmis, fld::velocity, 354514, E (newmis)->velocity.x + (qc::crandom () * 100.0f));
		QSETF (newmis, fld::velocity_y, 354520, E (newmis)->velocity.y + (qc::crandom () * 100.0f));
		QSETF (newmis, fld::velocity_z, 354526, E (newmis)->velocity.z + (qc::crandom () * 100.0f));
	}
	// rocket explosion
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::T_MissileTouch));
	qc::sound (G->self, qk::CHAN_WEAPON, QS ("boss1/throw.wav"), 1.0f, qk::ATTN_NORM);
	if (E (self->enemy)->health <= 0.0f)
	{
		game::playFrame (game::Fn (fnum::boss_idle1));
	}
}

// orig_mon_boss.qc:265
void boss_awake (Ent self)
{
	QCPP_FN (boss_awake);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	bi::setmodel (self, QS ("progs/boss.mdl"));
	bi::setsize (self, glm::vec3 (-128.0f, -128.0f, -24.0f), glm::vec3 (128.0f, 128.0f, 256.0f));
	if (G->skill == 0.0f)
	{
		self.set (&qfields::health, 1.0f);
	}
	else
	{
		self.set (&qfields::health, 3.0f);
	}
	self.set (&qfields::enemy, G->activator);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LAVASPLASH);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	self.set (&qfields::yaw_speed, 20.0f);
	game::playFrame (game::Fn (fnum::boss_rise1), self);
}

/*QUAKED monster_boss (1 0 0) (-128 -128 -24) (128 128 256)
*/
// orig_mon_boss.qc:292
void monster_boss (Ent self)
{
	QCPP_FN (monster_boss);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (QS ("progs/boss.mdl"));
	bi::precache_model (QS ("progs/lavaball.mdl"));
	bi::precache_sound (QS ("weapons/rocket1i.wav"));
	bi::precache_sound (QS ("boss1/out1.wav"));
	bi::precache_sound (QS ("boss1/sight1.wav"));
	bi::precache_sound (QS ("misc/power.wav"));
	bi::precache_sound (QS ("boss1/throw.wav"));
	bi::precache_sound (QS ("boss1/pain.wav"));
	bi::precache_sound (QS ("boss1/death.wav"));
	G->total_monsters = G->total_monsters + 1.0f;
	self.set (&qfields::use, game::Fn (fnum::boss_awake));
}

// orig_mon_boss.qc:321
void lightning_fire ()
{
	QCPP_FN (lightning_fire);
	if (G->time >= G->lightning_end)
	{
		G->self = G->le1;
		qc::door_go_down (game::self ());
		G->self = G->le2;
		qc::door_go_down (game::self ());
		return;
	}
	glm::vec3 p1 = (E (G->le1)->mins + E (G->le1)->maxs) * 0.5f;
	p1.z = E (G->le1)->absmin.z - 16.0f;
	glm::vec3 p2 = (E (G->le2)->mins + E (G->le2)->maxs) * 0.5f;
	p2.z = E (G->le2)->absmin.z - 16.0f;
	glm::vec3 v0 = qbi::normalize (p2 - p1) * 100.0f;
	p2 = p2 - v0;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::lightning_fire));
	qc::WriteByte (to::everyone (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyone (), TE_LIGHTNING3);
	qc::WriteEntity (to::everyone (), G->world);
	// WriteByte(MSG_ALL, 0); /* disambiguator ./
	qc::WriteByte (to::everyone (), 0.0f);
	qc::WriteVec3 (to::everyone (), p1);
	qc::WriteVec3 (to::everyone (), p2);
}

// The current goes through him (a Copper map's too: cu_lightning_use)
void boss_shocked (Ent self)
{
	QCPP_VM ();
	qc::sound (self, qk::CHAN_VOICE, QS ("boss1/pain.wav"), 1.0f, qk::ATTN_NORM);
	self.set (&qfields::health, self->health - 1.0f);
	if (self->health >= 2.0f)
	{
		game::playFrame (game::Fn (fnum::boss_shocka1), self);
	}
	else if (self->health == 1.0f)
	{
		game::playFrame (game::Fn (fnum::boss_shockb1), self);
	}
	else if (self->health == 0.0f)
	{
		game::playFrame (game::Fn (fnum::boss_shockc1), self);
	}
}

// orig_mon_boss.qc:354
void lightning_use ()
{
	QCPP_FN (lightning_use);
	if (G->lightning_end >= (G->time + 1.0f))
	{
		return;
	}
	G->le1 = Ent (bi::find (G->world, fld::target, QS ("lightning")).ofs ());
	G->le2 = Ent (bi::find (G->le1, fld::target, QS ("lightning")).ofs ());
	if (QCPP_ENOT (G->le1) || QCPP_ENOT (G->le2))
	{
		bi::objerror (QS ("missing lightning targets\n"));
		return;
	}
	if (((E (G->le1)->state != qk::STATE_TOP) && (E (G->le1)->state != qk::STATE_BOTTOM)) ||
	    (E (G->le2)->state != qk::STATE_TOP && E (G->le2)->state != qk::STATE_BOTTOM) ||
	    (E (G->le1)->state != E (G->le2)->state))
	{
		return;
	}
	G->le1.set (&qfields::nextthink, -1.0f);
	G->le2.set (&qfields::nextthink, -1.0f);
	G->lightning_end = G->time + 2.0f;
	qc::sound (G->self, qk::CHAN_VOICE, QS ("misc/power.wav"), 1.0f, qk::ATTN_NORM);
	qc::lightning_fire ();
	G->self = Ent (bi::find (G->world, fld::classname, QS ("monster_boss")).ofs ());
	if (!G->self)
	{
		return;
	}
	game::self ().set (&qfields::enemy, G->activator);
	if (E (G->le1)->state == qk::STATE_TOP && E (G->self)->health > 0.0f)
	{
		qc::boss_shocked (game::self ());
	}
}

/*QUAKED event_lightning (0 1 1) (-16 -16 -16) (16 16 16)
Just for boss level.
*/
// orig_mon_boss.qc:406
void event_lightning (Ent self)
{
	QCPP_FN (event_lightning);
	self.set (&qfields::use, game::Fn (fnum::lightning_use));
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_boss[] = {
	// orig_mon_boss.qc:54
	{fnum::boss_rise1, 0, fnum::boss_rise2, [] (Ent self) { qc::sound (self, qk::CHAN_WEAPON, QS ("boss1/out1.wav"), 1.0f, qk::ATTN_NORM); }}, // $rise1
	{fnum::boss_rise2, 1, fnum::boss_rise3, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, QS ("boss1/sight1.wav"), 1.0f, qk::ATTN_NORM); }}, // $rise2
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
	{fnum::boss_death1, 48, fnum::boss_death2, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, QS ("boss1/death.wav"), 1.0f, qk::ATTN_NORM); }}, // $death1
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
