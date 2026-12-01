// hip_mon_scrge.cpp -- the game code of QuakeC's hip_mon_scrge.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/hip_mon_scrge.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ScourgeCheckAttack = 6953;
constexpr int SCOURGE_FireSpikes = 6954;
constexpr int Attack_With_Tail = 6955;
constexpr int scourge_think = 6956;
constexpr int ai_right = 6957;
constexpr int ai_left = 6958;
constexpr int scourge_stand1 = 6959;
constexpr int scourge_stand2 = 6960;
constexpr int scourge_stand3 = 6961;
constexpr int scourge_stand4 = 6962;
constexpr int scourge_stand5 = 6963;
constexpr int scourge_stand6 = 6964;
constexpr int scourge_stand7 = 6965;
constexpr int scourge_stand8 = 6966;
constexpr int scourge_stand9 = 6967;
constexpr int scourge_stand10 = 6968;
constexpr int scourge_stand11 = 6969;
constexpr int scourge_stand12 = 6970;
constexpr int scourge_walk1 = 6971;
constexpr int scourge_walk2 = 6972;
constexpr int scourge_walk3 = 6973;
constexpr int scourge_walk4 = 6974;
constexpr int scourge_walk5 = 6975;
constexpr int scourge_walk6 = 6976;
constexpr int scourge_run1 = 6977;
constexpr int scourge_run2 = 6978;
constexpr int scourge_run3 = 6979;
constexpr int scourge_run4 = 6980;
constexpr int scourge_run5 = 6981;
constexpr int scourge_run6 = 6982;
constexpr int scourge_strafeleft1 = 6983;
constexpr int scourge_strafeleft2 = 6984;
constexpr int scourge_strafeleft3 = 6985;
constexpr int scourge_strafeleft4 = 6986;
constexpr int scourge_strafeleft5 = 6987;
constexpr int scourge_strafeleft6 = 6988;
constexpr int scourge_straferight1 = 6989;
constexpr int scourge_straferight2 = 6990;
constexpr int scourge_straferight3 = 6991;
constexpr int scourge_straferight4 = 6992;
constexpr int scourge_straferight5 = 6993;
constexpr int scourge_straferight6 = 6994;
constexpr int scourge_turn1 = 6995;
constexpr int scourge_turn2 = 6996;
constexpr int scourge_turn3 = 6997;
constexpr int scourge_turn4 = 6998;
constexpr int scourge_turn5 = 6999;
constexpr int scourge_turn6 = 7000;
constexpr int scourge_atk1 = 7001;
constexpr int scourge_atk2 = 7002;
constexpr int scourge_atk3 = 7003;
constexpr int scourge_atk4 = 7004;
constexpr int scourge_atk5 = 7005;
constexpr int scourge_atk6 = 7006;
constexpr int scourge_atk7 = 7007;
constexpr int scourge_atk8 = 7008;
constexpr int scourge_melee1 = 7009;
constexpr int scourge_melee2 = 7010;
constexpr int scourge_melee3 = 7011;
constexpr int scourge_melee4 = 7012;
constexpr int scourge_melee5 = 7013;
constexpr int scourge_melee6 = 7014;
constexpr int scourge_melee7 = 7015;
constexpr int scourge_melee8 = 7016;
constexpr int scourge_melee9 = 7017;
constexpr int scourge_melee10 = 7018;
constexpr int scourge_melee11 = 7019;
constexpr int scourge_pain1 = 7020;
constexpr int scourge_pain2 = 7021;
constexpr int scourge_pain3 = 7022;
constexpr int scourge_pain4 = 7023;
constexpr int scourge_pain5 = 7024;
constexpr int scourge_pain = 7025;
constexpr int ScourgeDrop = 7026;
constexpr int scourge_die1 = 7027;
constexpr int scourge_die2 = 7028;
constexpr int scourge_die3 = 7029;
constexpr int scourge_die4 = 7030;
constexpr int scourge_die5 = 7031;
constexpr int scourge_die = 7032;
constexpr int scourge_melee = 7033;
constexpr int ScourgeTriggerThink = 7034;
constexpr int ScourgeTriggerTouch = 7035;
constexpr int monster_scourge = 7036;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hipnotic {62108}; // "Hipnotic"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_scourg_mdl {53719}; // "progs/h_scourg.mdl"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm progs_s_light_mdl {55594}; // "progs/s_light.mdl"
constexpr game::StrImm progs_scor_mdl {56452}; // "progs/scor.mdl"
constexpr game::StrImm progs_spike_mdl {57017}; // "progs/spike.mdl"
constexpr game::StrImm scourge_idle_wav {55945}; // "scourge/idle.wav"
constexpr game::StrImm scourge_pain2_wav {62234}; // "scourge/pain2.wav"
constexpr game::StrImm scourge_pain_wav {62233}; // "scourge/pain.wav"
constexpr game::StrImm scourge_sight_wav {53657}; // "scourge/sight.wav"
constexpr game::StrImm scourge_tailswng_wav {62232}; // "scourge/tailswng.wav"
constexpr game::StrImm scourge_walk_wav {62230}; // "scourge/walk.wav"
constexpr game::StrImm shambler_smack_wav {55603}; // "shambler/smack.wav"
constexpr game::StrImm sound_misc_null_wav {62123}; // "sound/misc/null.wav"
constexpr game::StrImm sound_scourge_idle_wav {62235}; // "sound/scourge/idle.wav"
constexpr game::StrImm sound_scourge_pain2_wav {62237}; // "sound/scourge/pain2.wav"
constexpr game::StrImm sound_scourge_pain_wav {62236}; // "sound/scourge/pain.wav"
constexpr game::StrImm sound_scourge_sight_wav {62238}; // "sound/scourge/sight.wav"
constexpr game::StrImm sound_scourge_tailswng_wav {62239}; // "sound/scourge/tailswng.wav"
constexpr game::StrImm sound_scourge_walk_wav {62240}; // "sound/scourge/walk.wav"
constexpr game::StrImm sound_shambler_smack_wav {62241}; // "sound/shambler/smack.wav"
constexpr game::StrImm sound_weapons_rocket1i_wav {62242}; // "sound/weapons/rocket1i.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_mon_scrge.qc:38
float ScourgeCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ScourgeCheckAttack);
	float t3 = F (86279); // (read before written on a path: the VM's slot)
	float chance, ternary, t0;
	int targ;
	glm::vec3 spot1, spot2;
	// entity targ = self.enemy;
	targ = self->enemy.ofs ();
	// vector spot1 = self.origin + self.view_ofs;
	spot1 = self->origin + self->view_ofs;
	// vector spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, Ent (targ)));
	spot2 = QV (OFS_RETURN) + E (targ)->view_ofs;
	// if(self.vr_ai_gate <= 0 && vlen(spot1 - spot2) <= 100)
	t0 = self->vr_ai_gate <= 0.0f;
	if (QI (t0))
	{
		t3 = qbi::vlen (spot1 - spot2) <= 100.0f;
	}
	if (t0 && t3)
	{
		// if(CanDamage(self.enemy, self))
		t0 = qc::CanDamage (self, self->enemy, self) != 0.0f;
		if (QI (t0))
		{
			// self.attack_state = AS_MELEE;
			self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return TRUE;
			return G->TRUE_;
		}
		// if(time < self.attack_finished)
	}
	if (G->time < self->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!enemy_vis)
	if (!QI (G->enemy_vis))
	{
		// return FALSE;
		return 0.0f;
	}
	// float chance = spot2_z - spot1_z;
	chance = spot2.z - spot1.z;
	// if(chance > 64)
	if (chance > 64.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(chance < -200)
	if (chance < -200.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(vlen(spot1 - spot2) > 1000)
	t0 = qbi::vlen (spot1 - spot2) > 1000.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(vlen(spot1 - spot2) < 150)
	t0 = qbi::vlen (spot1 - spot2) < 150.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (self->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	bi::traceline (spot1, spot2, ternary, self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return 0.0f;
	}
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent.ofs () != targ && !qc::VR_Lean_Clear (self, Ent (targ)))
	{
		// return FALSE;    // don't have a clear shot
		return 0.0f;
	}
	// self.attack_state = AS_MISSILE;
	self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::SUB_AttackFinished (self, 2.0f + t0);
	// return TRUE;
	return G->TRUE_;
}

// hip_mon_scrge.qc:91
void SCOURGE_FireSpikes (float ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SCOURGE_FireSpikes);
	const Ent self = game::self ();
	float t0;
	glm::vec3 src, vec, v0;
	// ai_face();
	qc::ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// vector src = self.origin - '0 0 19' + v_right*ox + v_forward*14;
	v0 = (self->origin - glm::vec3 (0.0f, 0.0f, 19.0f)) + (G->v_right * ox);
	src = v0 + (G->v_forward * 14.0f);
	// if(!VR_AI_ShotReady(src)) { return; }
	t0 = qc::VR_AI_ShotReady (self, src);
	if (!QI (t0))
	{
		return;
	}
	// vector vec = (VR_AI_Origin(self.enemy) + (200*v_forward)) - src;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	vec = (QV (OFS_RETURN) + (200.0f * G->v_forward)) - src;
	// vec = VR_AimCone_Bend(normalize(vec), VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	vec = qc::VR_AimCone_Bend (self, qbi::normalize (vec), G->TRUE_);
	// sound(self, CHAN_WEAPON, "weapons/rocket1i.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_rocket1i_wav, 1.0f, G->TRUE_);
	// launch_spike(src, vec);
	qc::launch_spike (src, vec);
	// self.attack_finished = time + 0.2;
	self.set (&qfields::attack_finished, G->time + 0.200000003f);
	// }
}

// hip_mon_scrge.qc:107
void Attack_With_Tail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Attack_With_Tail);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// VR_MeleeArc_Face(); // QVR: (melee arc: fight.qc)
	qc::VR_MeleeArc_Face (game::self ());
	// vector delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, TRUE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, G->cVR_OffHand, G->TRUE_));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		return;
	}
	// float ldmg = (random() + random() + random()) * 40;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 40.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// sound(self, CHAN_WEAPON, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::shambler_smack_wav, 1.0f, G->TRUE_);
	// SpawnMeatSpray(self.origin + v_forward*16, crandom() * 50 * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI (qc::crandom () * 50.0f);
	qc::SpawnMeatSpray (game::self (), v0, QF (t0) * G->v_right);
	// };
}

// hip_mon_scrge.qc:124
void scourge_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_think);
	float t0;
	int t1 = I (86279); // (read before written on a path: the VM's slot)
	int trig;
	// if(!self.state)
	if (!QI (self->state))
	{
		// entity trig = spawn();
		trig = bi::spawn ().ofs ();
		// trig.angles = '0 0 0';
		Ent (trig).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		// trig.solid = SOLID_TRIGGER;
		Ent (trig).set (&qfields::solid, G->TRUE_);
		// setsize(trig, '-64 -64 -24', '64 64 64');
		bi::setsize (Ent (trig), glm::vec3 (-64.0f, -64.0f, -24.0f), glm::vec3 (64.0f, 64.0f, 64.0f));
		// trig.takedamage = DAMAGE_NO;
		Ent (trig).set (&qfields::takedamage, 0.0f);
		// trig.movetype = MOVETYPE_NONE;
		Ent (trig).set (&qfields::movetype, 0.0f);
		// trig.modelindex = 0;
		Ent (trig).set (&qfields::modelindex, 0.0f);
		// trig.model = "";
		Ent (trig).set (&qfields::model, qstr::empty);
		// trig.lastvictim = self;
		Ent (trig).set (&qfields::lastvictim, self);
		// trig.think = ScourgeTriggerThink;
		Ent (trig).set (&qfields::think, G->ScourgeTriggerThink);
		// trig.touch = ScourgeTriggerTouch;
		Ent (trig).set (&qfields::touch, G->ScourgeTriggerTouch);
		// trig.nextthink = time + 0.1 + random();
		t0 = G->time + 0.100000001f;
		t0 = t0 + qbi::random ();
		t1 = QCPP_ADDRESS (trig, fld::nextthink, 374089);
		QCPP_STOREP (t1, QI (t0));
		// setorigin(trig, self.origin);
		bi::setorigin (Ent (trig), self->origin);
		// self.lastvictim = trig;
		self.set (&qfields::lastvictim, Ent (trig));
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
	}
	// if((self.spawnsilent == 0) && (self.spawnmulti == 1))
	t0 = self->spawnsilent == 0.0f;
	if (QI (t0))
	{
		t1 = QI (self->spawnmulti == 1.0f);
	}
	if (t0 && QF (t1))
	{
		// sound(self, CHAN_BODY, "misc/null.wav", 1, ATTN_IDLE);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_null_wav, 1.0f, G->VR_ATT_DAGGER_);
		// else if((self.spawnsilent == 1) && (self.spawnmulti == 0))
	}
	else
	{
		t0 = self->spawnsilent == 1.0f;
		if (QI (t0))
		{
			t1 = QI (self->spawnmulti == 0.0f);
		}
		if (t0 && QF (t1))
		{
			// sound(self, CHAN_BODY, "scourge/walk.wav", 1, ATTN_IDLE);
			qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::scourge_walk_wav, 1.0f, G->VR_ATT_DAGGER_);
		}
		// self.spawnmulti = self.spawnsilent;
	}
	self.set (&qfields::spawnmulti, self->spawnsilent);
	// };
}

// hip_mon_scrge.qc:157
void ai_right (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_right);
	// walkmove((self.angles_y+90), dist);
	bi::walkmove (self->angles.y + 90.0f, dist);
	// };
}

// hip_mon_scrge.qc:162
void ai_left (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_left);
	// walkmove((self.angles_y+270), dist);
	bi::walkmove (self->angles.y + 270.0f, dist);
	// };
}

// hip_mon_scrge.qc:168
void scourge_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand1);
	// void()   scourge_stand1  =[ $stand1.asc, scourge_stand2  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (0.0f, G->scourge_stand2);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:169
void scourge_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand2);
	// void()   scourge_stand2  =[ $stand2.asc, scourge_stand3  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (1.0f, G->scourge_stand3);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:170
void scourge_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand3);
	// void()   scourge_stand3  =[ $stand3.asc, scourge_stand4  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (2.0f, G->scourge_stand4);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:171
void scourge_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand4);
	// void()   scourge_stand4  =[ $stand4.asc, scourge_stand5  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (3.0f, G->scourge_stand5);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:172
void scourge_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand5);
	// void()   scourge_stand5  =[ $stand5.asc, scourge_stand6  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (4.0f, G->scourge_stand6);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:173
void scourge_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand6);
	// void()   scourge_stand6  =[ $stand6.asc, scourge_stand7  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (5.0f, G->scourge_stand7);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:174
void scourge_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand7);
	// void()   scourge_stand7  =[ $stand7.asc, scourge_stand8  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (6.0f, G->scourge_stand8);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:175
void scourge_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand8);
	// void()   scourge_stand8  =[ $stand8.asc, scourge_stand9  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (7.0f, G->scourge_stand9);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:176
void scourge_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand9);
	// void()   scourge_stand9  =[ $stand9.asc, scourge_stand10  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (8.0f, G->scourge_stand10);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:177
void scourge_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand10);
	// void()   scourge_stand10  =[ $stand10.asc, scourge_stand11  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (9.0f, G->scourge_stand11);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:178
void scourge_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand11);
	// void()   scourge_stand11  =[ $stand11.asc, scourge_stand12  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (10.0f, G->scourge_stand12);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:179
void scourge_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_stand12);
	// void()   scourge_stand12  =[ $stand12.asc, scourge_stand1  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	game::self ().state (11.0f, G->scourge_stand1);
	game::self ().set (&qfields::spawnsilent, 0.0f);
	qc::ai_stand ();
	qc::scourge_think (game::self ());
}

// hip_mon_scrge.qc:181
void scourge_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_walk1);
	float t0;
	// void()   scourge_walk1   =[ $walk1.asc , scourge_walk2   ] {
	game::self ().state (12.0f, G->scourge_walk2);
	// if(random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (QI (t0))
	{
		// sound(self, CHAN_VOICE, "scourge/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::scourge_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// self.spawnsilent = 1;
	game::self ().set (&qfields::spawnsilent, 1.0f);
	// scourge_think();
	qc::scourge_think (game::self ());
	// ai_walk(8);};
	qc::ai_walk (8.0f);
}

// hip_mon_scrge.qc:187
void scourge_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_walk2);
	// void()   scourge_walk2   =[ $walk2.asc , scourge_walk3   ] {ai_walk(8);};
	game::self ().state (13.0f, G->scourge_walk3);
	qc::ai_walk (8.0f);
}

// hip_mon_scrge.qc:188
void scourge_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_walk3);
	// void()   scourge_walk3   =[ $walk3.asc , scourge_walk4   ] {ai_walk(8);};
	game::self ().state (14.0f, G->scourge_walk4);
	qc::ai_walk (8.0f);
}

// hip_mon_scrge.qc:189
void scourge_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_walk4);
	// void()   scourge_walk4   =[ $walk4.asc , scourge_walk5   ] {ai_walk(8);};
	game::self ().state (15.0f, G->scourge_walk5);
	qc::ai_walk (8.0f);
}

// hip_mon_scrge.qc:190
void scourge_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_walk5);
	// void()   scourge_walk5   =[ $walk5.asc , scourge_walk6   ] {ai_walk(8);};
	game::self ().state (16.0f, G->scourge_walk6);
	qc::ai_walk (8.0f);
}

// hip_mon_scrge.qc:191
void scourge_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_walk6);
	// void()   scourge_walk6   =[ $walk6.asc , scourge_walk1   ] {ai_walk(8);};
	game::self ().state (17.0f, G->scourge_walk1);
	qc::ai_walk (8.0f);
}

// hip_mon_scrge.qc:193
void scourge_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_run1);
	float t0;
	// void()   scourge_run1 =[ $walk1.asc  , scourge_run2 ] {
	game::self ().state (12.0f, G->scourge_run2);
	// if(random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (QI (t0))
	{
		// sound(self, CHAN_VOICE, "scourge/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::scourge_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// self.spawnsilent = 1;
	game::self ().set (&qfields::spawnsilent, 1.0f);
	// scourge_think();
	qc::scourge_think (game::self ());
	// ai_run(18);};
	qc::ai_run (18.0f);
}

// hip_mon_scrge.qc:199
void scourge_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_run2);
	// void()   scourge_run2 =[ $walk2.asc  , scourge_run3 ] {scourge_think();ai_run(14);};
	game::self ().state (13.0f, G->scourge_run3);
	qc::scourge_think (game::self ());
	qc::ai_run (14.0f);
}

// hip_mon_scrge.qc:200
void scourge_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_run3);
	// void()   scourge_run3 =[ $walk3.asc  , scourge_run4 ] {ai_run(14);};
	game::self ().state (14.0f, G->scourge_run4);
	qc::ai_run (14.0f);
}

// hip_mon_scrge.qc:201
void scourge_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_run4);
	// void()   scourge_run4 =[ $walk4.asc  , scourge_run5 ] {ai_run(14);};
	game::self ().state (15.0f, G->scourge_run5);
	qc::ai_run (14.0f);
}

// hip_mon_scrge.qc:202
void scourge_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_run5);
	// void()   scourge_run5 =[ $walk5.asc  , scourge_run6 ] {ai_run(14);};
	game::self ().state (16.0f, G->scourge_run6);
	qc::ai_run (14.0f);
}

// hip_mon_scrge.qc:203
void scourge_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_run6);
	// void()   scourge_run6 =[ $walk6.asc  , scourge_run1 ] {ai_run(14);};
	game::self ().state (17.0f, G->scourge_run1);
	qc::ai_run (14.0f);
}

// hip_mon_scrge.qc:205
void scourge_strafeleft1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_strafeleft1);
	// void()   scourge_strafeleft1   =[ $walk1.asc , scourge_strafeleft2   ] {self.spawnsilent = 1;scourge_think();ai_left(20);};
	self.state (12.0f, G->scourge_strafeleft2);
	self.set (&qfields::spawnsilent, 1.0f);
	qc::scourge_think (self);
	qc::ai_left (self, 20.0f);
}

// hip_mon_scrge.qc:206
void scourge_strafeleft2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_strafeleft2);
	// void()   scourge_strafeleft2   =[ $walk2.asc , scourge_strafeleft3   ] {ai_left(20);};
	self.state (13.0f, G->scourge_strafeleft3);
	qc::ai_left (self, 20.0f);
}

// hip_mon_scrge.qc:207
void scourge_strafeleft3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_strafeleft3);
	// void()   scourge_strafeleft3   =[ $walk3.asc , scourge_strafeleft4   ] {ai_left(20);};
	self.state (14.0f, G->scourge_strafeleft4);
	qc::ai_left (self, 20.0f);
}

// hip_mon_scrge.qc:208
void scourge_strafeleft4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_strafeleft4);
	// void()   scourge_strafeleft4   =[ $walk4.asc , scourge_strafeleft5   ] {ai_left(14);};
	self.state (15.0f, G->scourge_strafeleft5);
	qc::ai_left (self, 14.0f);
}

// hip_mon_scrge.qc:209
void scourge_strafeleft5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_strafeleft5);
	// void()   scourge_strafeleft5   =[ $walk5.asc , scourge_strafeleft6   ] {ai_left(14);};
	self.state (16.0f, G->scourge_strafeleft6);
	qc::ai_left (self, 14.0f);
}

// hip_mon_scrge.qc:210
void scourge_strafeleft6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_strafeleft6);
	// void()   scourge_strafeleft6   =[ $walk6.asc , scourge_run1   ] {ai_left(14);};
	self.state (17.0f, G->scourge_run1);
	qc::ai_left (self, 14.0f);
}

// hip_mon_scrge.qc:212
void scourge_straferight1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_straferight1);
	// void()   scourge_straferight1   =[ $walk1.asc , scourge_straferight2   ] {self.spawnsilent = 1;scourge_think();ai_right(20);};
	self.state (12.0f, G->scourge_straferight2);
	self.set (&qfields::spawnsilent, 1.0f);
	qc::scourge_think (self);
	qc::ai_right (self, 20.0f);
}

// hip_mon_scrge.qc:213
void scourge_straferight2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_straferight2);
	// void()   scourge_straferight2   =[ $walk2.asc , scourge_straferight3   ] {ai_right(20);};
	self.state (13.0f, G->scourge_straferight3);
	qc::ai_right (self, 20.0f);
}

// hip_mon_scrge.qc:214
void scourge_straferight3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_straferight3);
	// void()   scourge_straferight3   =[ $walk3.asc , scourge_straferight4   ] {ai_right(20);};
	self.state (14.0f, G->scourge_straferight4);
	qc::ai_right (self, 20.0f);
}

// hip_mon_scrge.qc:215
void scourge_straferight4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_straferight4);
	// void()   scourge_straferight4   =[ $walk4.asc , scourge_straferight5   ] {ai_right(14);};
	self.state (15.0f, G->scourge_straferight5);
	qc::ai_right (self, 14.0f);
}

// hip_mon_scrge.qc:216
void scourge_straferight5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_straferight5);
	// void()   scourge_straferight5   =[ $walk5.asc , scourge_straferight6   ] {ai_right(14);};
	self.state (16.0f, G->scourge_straferight6);
	qc::ai_right (self, 14.0f);
}

// hip_mon_scrge.qc:217
void scourge_straferight6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_straferight6);
	// void()   scourge_straferight6   =[ $walk6.asc , scourge_run1   ] {ai_right(14);};
	self.state (17.0f, G->scourge_run1);
	qc::ai_right (self, 14.0f);
}

// hip_mon_scrge.qc:219
void scourge_turn1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_turn1);
	// void()   scourge_turn1  =[ $walk1.asc, scourge_turn2  ] {self.spawnsilent = 1;scourge_think();ai_turn_in_place();};
	self.state (12.0f, G->scourge_turn2);
	self.set (&qfields::spawnsilent, 1.0f);
	qc::scourge_think (self);
	qc::ai_turn_in_place (self);
}

// hip_mon_scrge.qc:220
void scourge_turn2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_turn2);
	// void()   scourge_turn2  =[ $walk2.asc, scourge_turn3  ] {ai_turn_in_place();};
	self.state (13.0f, G->scourge_turn3);
	qc::ai_turn_in_place (self);
}

// hip_mon_scrge.qc:221
void scourge_turn3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_turn3);
	// void()   scourge_turn3  =[ $walk3.asc, scourge_turn4  ] {ai_turn_in_place();};
	self.state (14.0f, G->scourge_turn4);
	qc::ai_turn_in_place (self);
}

// hip_mon_scrge.qc:222
void scourge_turn4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_turn4);
	// void()   scourge_turn4  =[ $walk4.asc, scourge_turn5  ] {ai_turn_in_place();};
	self.state (15.0f, G->scourge_turn5);
	qc::ai_turn_in_place (self);
}

// hip_mon_scrge.qc:223
void scourge_turn5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_turn5);
	// void()   scourge_turn5  =[ $walk5.asc, scourge_turn6  ] {ai_turn_in_place();};
	self.state (16.0f, G->scourge_turn6);
	qc::ai_turn_in_place (self);
}

// hip_mon_scrge.qc:224
void scourge_turn6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_turn6);
	// void()   scourge_turn6  =[ $walk6.asc, scourge_turn1  ] {ai_turn_in_place();};
	self.state (17.0f, G->scourge_turn1);
	qc::ai_turn_in_place (self);
}

// hip_mon_scrge.qc:226
void scourge_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_atk1);
	const Ent self = game::self ();
	// void()   scourge_atk1 =[ $shoot1.asc,   scourge_atk2 ]
	self.state (18.0f, G->scourge_atk2);
	// self.spawnsilent = 0;
	self.set (&qfields::spawnsilent, 0.0f);
	// scourge_think();
	qc::scourge_think (self);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(40);
	qc::SCOURGE_FireSpikes (40.0f);
	// };
}

// hip_mon_scrge.qc:233
void scourge_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_atk2);
	const Ent self = game::self ();
	// void()   scourge_atk2 =[ $shoot2.asc,   scourge_atk3 ]
	self.state (19.0f, G->scourge_atk3);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-56);
	qc::SCOURGE_FireSpikes (-56.0f);
	// };
}

// hip_mon_scrge.qc:238
void scourge_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_atk3);
	const Ent self = game::self ();
	// void()   scourge_atk3 =[ $shoot1.asc,   scourge_atk4 ]
	self.state (18.0f, G->scourge_atk4);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-40);
	qc::SCOURGE_FireSpikes (-40.0f);
	// };
}

// hip_mon_scrge.qc:243
void scourge_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_atk4);
	const Ent self = game::self ();
	// void()   scourge_atk4 =[ $shoot2.asc,   scourge_atk5 ]
	self.state (19.0f, G->scourge_atk5);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(56);
	qc::SCOURGE_FireSpikes (56.0f);
	// };
}

// hip_mon_scrge.qc:248
void scourge_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_atk5);
	const Ent self = game::self ();
	// void()   scourge_atk5 =[ $shoot1.asc,   scourge_atk6 ]
	self.state (18.0f, G->scourge_atk6);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(40);
	qc::SCOURGE_FireSpikes (40.0f);
	// };
}

// hip_mon_scrge.qc:253
void scourge_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_atk6);
	const Ent self = game::self ();
	// void()   scourge_atk6 =[ $shoot2.asc,   scourge_atk7 ]
	self.state (19.0f, G->scourge_atk7);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-56);
	qc::SCOURGE_FireSpikes (-56.0f);
	// };
}

// hip_mon_scrge.qc:258
void scourge_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_atk7);
	const Ent self = game::self ();
	// void()   scourge_atk7 =[ $shoot1.asc,   scourge_atk8 ]
	self.state (18.0f, G->scourge_atk8);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-40);
	qc::SCOURGE_FireSpikes (-40.0f);
	// };
}

// hip_mon_scrge.qc:263
void scourge_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_atk8);
	const Ent self = game::self ();
	// void()   scourge_atk8 =[ $shoot2.asc,   scourge_run1 ]
	self.state (19.0f, G->scourge_run1);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(56);
	qc::SCOURGE_FireSpikes (56.0f);
	// SUB_AttackFinished (4*random());
	qc::SUB_AttackFinished (self, 4.0f * qbi::random ());
	// };
}

// hip_mon_scrge.qc:270
void scourge_melee1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee1);
	// void()   scourge_melee1 =[ $sting1.asc,   scourge_melee2 ] {self.spawnsilent = 0;scourge_think();ai_charge(3);};
	self.state (20.0f, G->scourge_melee2);
	self.set (&qfields::spawnsilent, 0.0f);
	qc::scourge_think (self);
	qc::ai_charge (self, 3.0f);
}

// hip_mon_scrge.qc:271
void scourge_melee2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee2);
	// void()   scourge_melee2 =[ $sting2.asc,   scourge_melee3 ] {ai_charge(3);};
	self.state (21.0f, G->scourge_melee3);
	qc::ai_charge (self, 3.0f);
}

// hip_mon_scrge.qc:272
void scourge_melee3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee3);
	// void()   scourge_melee3 =[ $sting3.asc,   scourge_melee4 ] {ai_charge(2);};
	self.state (22.0f, G->scourge_melee4);
	qc::ai_charge (self, 2.0f);
}

// hip_mon_scrge.qc:273
void scourge_melee4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee4);
	// void()   scourge_melee4 =[ $sting4.asc,   scourge_melee5 ] {ai_charge(2);};
	self.state (23.0f, G->scourge_melee5);
	qc::ai_charge (self, 2.0f);
}

// hip_mon_scrge.qc:274
void scourge_melee5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee5);
	// void()   scourge_melee5 =[ $sting5.asc,   scourge_melee6 ]
	self.state (24.0f, G->scourge_melee6);
	// sound(self, CHAN_WEAPON, "scourge/tailswng.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::scourge_tailswng_wav, 1.0f, G->TRUE_);
	// ai_charge(3);
	qc::ai_charge (self, 3.0f);
	// };
}

// hip_mon_scrge.qc:279
void scourge_melee6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee6);
	// void()   scourge_melee6 =[ $sting6.asc,   scourge_melee7 ] {ai_charge(1);};
	self.state (25.0f, G->scourge_melee7);
	qc::ai_charge (self, 1.0f);
}

// hip_mon_scrge.qc:280
void scourge_melee7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee7);
	// void()   scourge_melee7   =[ $sting7.asc,   scourge_melee8   ]
	game::self ().state (26.0f, G->scourge_melee8);
	// Attack_With_Tail();
	qc::Attack_With_Tail ();
	// };
}

// hip_mon_scrge.qc:284
void scourge_melee8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee8);
	// void()   scourge_melee8   =[ $sting8.asc,   scourge_melee9   ] {ai_face();};
	self.state (27.0f, G->scourge_melee9);
	qc::ai_face (self);
}

// hip_mon_scrge.qc:285
void scourge_melee9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee9);
	// void()   scourge_melee9   =[ $sting9.asc,   scourge_melee10   ] {ai_face();};
	self.state (28.0f, G->scourge_melee10);
	qc::ai_face (self);
}

// hip_mon_scrge.qc:286
void scourge_melee10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee10);
	// void()   scourge_melee10   =[ $sting10.asc,   scourge_melee11   ] {ai_face();};
	self.state (29.0f, G->scourge_melee11);
	qc::ai_face (self);
}

// hip_mon_scrge.qc:287
void scourge_melee11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee11);
	// void()   scourge_melee11   =[ $sting11.asc,  scourge_run1 ] {ai_face();
	self.state (30.0f, G->scourge_run1);
	qc::ai_face (self);
	// SUB_CheckRefire (scourge_melee1);
	qc::SUB_CheckRefire (self, G->scourge_melee1);
	// };
}

// hip_mon_scrge.qc:291
void scourge_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_pain1);
	// void()   scourge_pain1  =[ $pain1.asc, scourge_pain2  ] {self.spawnsilent = 0;scourge_think();};
	self.state (31.0f, G->scourge_pain2);
	self.set (&qfields::spawnsilent, 0.0f);
	qc::scourge_think (self);
}

// hip_mon_scrge.qc:292
void scourge_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_pain2);
	// void()   scourge_pain2  =[ $pain2.asc, scourge_pain3  ] {};
	game::self ().state (32.0f, G->scourge_pain3);
}

// hip_mon_scrge.qc:293
void scourge_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_pain3);
	// void()   scourge_pain3  =[ $pain3.asc, scourge_pain4  ] {};
	game::self ().state (33.0f, G->scourge_pain4);
}

// hip_mon_scrge.qc:294
void scourge_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_pain4);
	// void()   scourge_pain4  =[ $pain4.asc, scourge_pain5  ] {};
	game::self ().state (34.0f, G->scourge_pain5);
}

// hip_mon_scrge.qc:295
void scourge_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_pain5);
	// void()   scourge_pain5  =[ $pain5.asc, scourge_run1 ] {};
	game::self ().state (35.0f, G->scourge_run1);
}

// hip_mon_scrge.qc:298
void scourge_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_pain);
	[[maybe_unused]] float r;
	float t0;
	// if(random()*50 > damage)
	t0 = qbi::random () * 50.0f;
	if (t0 > damage)
	{
		// return; // didn't flinch
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// float r = random();
	r = qbi::random ();
	// sound(self, CHAN_VOICE, "scourge/pain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::scourge_pain_wav, 1.0f, G->TRUE_);
	// self.pain_finished = time + 2.0;
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// scourge_pain1();
	qc::scourge_pain1 (self);
	// };
}

// hip_mon_scrge.qc:315
void ScourgeDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ScourgeDrop);
	const Ent self = game::self ();
	int entPlayer, t0;
	// entity entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop ().ofs ();
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(entPlayer != world && ShouldDropEnemyWpn(0.45))
	t0 = QI (entPlayer != G->world.ofs ());
	if (t0)
	{
		F (OFS_RETURN) = qc::ShouldDropEnemyWpn (0.449999988f);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_NAILGUN, 0.4))
		t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 7.0f, 0.400000006f));
		if (!t0)
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_NAILGUN, 0.5))
			t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 6.0f, 0.5f));
			if (!t0)
			{
			}
			// }
		}
	}
}

// hip_mon_scrge.qc:328
void scourge_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_die1);
	// void()   scourge_die1 =[ $death1.asc, scourge_die2 ] {self.spawnsilent = 0;scourge_think();};
	self.state (36.0f, G->scourge_die2);
	self.set (&qfields::spawnsilent, 0.0f);
	qc::scourge_think (self);
}

// hip_mon_scrge.qc:329
void scourge_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_die2);
	// void()   scourge_die2 =[ $death2.asc, scourge_die3 ] {};
	game::self ().state (37.0f, G->scourge_die3);
}

// hip_mon_scrge.qc:330
void scourge_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_die3);
	// void()   scourge_die3 =[ $death3.asc, scourge_die4 ] {ScourgeDrop();};
	game::self ().state (38.0f, G->scourge_die4);
	qc::ScourgeDrop ();
}

// hip_mon_scrge.qc:331
void scourge_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_die4);
	// void()   scourge_die4 =[ $death4.asc, scourge_die5 ] {};
	game::self ().state (39.0f, G->scourge_die5);
}

// hip_mon_scrge.qc:332
void scourge_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_die5);
	// void()   scourge_die5 =[ $death5.asc, scourge_die5 ] {};
	game::self ().state (40.0f, G->scourge_die5);
}

// hip_mon_scrge.qc:335
void scourge_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_die);
	const Ent self = game::self ();
	// if(self.lastvictim != world)
	if (self->lastvictim != G->world)
	{
		// remove(self.lastvictim);
		bi::remove (self->lastvictim);
	}
	// self.spawnsilent = 0;
	self.set (&qfields::spawnsilent, 0.0f);
	// scourge_think();
	qc::scourge_think (self);
	// if(self.health < -35)
	if (self->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_scourg.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_scourg_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// ScourgeDrop();
		qc::ScourgeDrop ();
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "scourge/pain2.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::scourge_pain2_wav, 1.0f, G->TRUE_);
	// scourge_die1();
	qc::scourge_die1 (self);
	// };
}

// hip_mon_scrge.qc:364
void scourge_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee);
	// scourge_melee1();
	qc::scourge_melee1 (self);
	// SUB_AttackFinished (2*random());
	QCPP_BUILTIN (374593, 0, 7); // random
	qc::SUB_AttackFinished (self, 2.0f * F (OFS_RETURN));
	// }
}

// hip_mon_scrge.qc:370
void ScourgeTriggerThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ScourgeTriggerThink);
	int targ;
	// if(self.lastvictim.health<=0)
	if (E (self->lastvictim)->health <= 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// entity targ = self.lastvictim;
	targ = self->lastvictim.ofs ();
	// makevectors(targ.angles);
	bi::makevectors (E (targ)->angles);
	// setorigin(self, targ.origin + (v_forward*300));
	bi::setorigin (self, E (targ)->origin + (G->v_forward * 300.0f));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// hip_mon_scrge.qc:384
void ScourgeTriggerTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ScourgeTriggerTouch);
	float t1;
	int targ;
	glm::vec3 dir;
	// if(other.flags & (FL_MONSTER | FL_CLIENT))
	if ((float)((int)E (G->other)->flags & (int)40.0f) != 0.0f)
	{
		// return;
		return;
	}
	// if(other.movetype != MOVETYPE_FLYMISSILE)
	if (E (G->other)->movetype != G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// return;
		return;
	}
	// entity targ = self.lastvictim;
	targ = E (G->self)->lastvictim.ofs ();
	// if(targ.health <= 0)
	if (E (targ)->health <= 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// vector dir = targ.origin - other.origin;
	dir = E (targ)->origin - E (G->other)->origin;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// if((dir * normalize(other.velocity))<0.8)
	t1 = qdot (dir, qbi::normalize (E (G->other)->velocity));
	if (t1 < 0.800000012f)
	{
		// return;
		return;
	}
	// if(time > self.lastvictim.duration)
	if (G->time > E (E (G->self)->lastvictim)->duration)
	{
		// tempent = self;
		// self = targ;
		{
			const SelfScope selfScope {Ent (targ)};
			// if(random()<0.5)
			t1 = qbi::random () < 0.5f;
			if (QI (t1))
			{
				// scourge_strafeleft1();
				qc::scourge_strafeleft1 (game::self ());
				// else
				// scourge_straferight1();
			}
			else
			{
				qc::scourge_straferight1 (game::self ());
				// self = tempent;
			}
		}
		// self.lastvictim.duration = time + 1.25;
		Ent (E (G->self)->lastvictim).set (&qfields::duration, G->time + 1.25f);
	}
	// };
}

/*QUAKED monster_scourge (1 0 0) (-16 -16 -24) (16 16 40) Ambush

*/
// hip_mon_scrge.qc:425
void monster_scourge (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_scourge);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/h_scourg.mdl", "progs/laser.mdl", "progs/s_light.mdl", "progs/scor.mdl") && VR_Has4("sound/misc/null.wav", "sound/scourg
	t0 = qc::VR_Has4 (qstr::progs_h_scourg_mdl, qstr::progs_laser_mdl, qstr::progs_s_light_mdl, qstr::progs_scor_mdl);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_misc_null_wav,
		                              qstr::sound_scourge_idle_wav,
		                              qstr::sound_scourge_pain_wav,
		                              qstr::sound_scourge_pain2_wav);
	}
	t0 = (t0 && F (OFS_RETURN)) &&
	     qc::VR_Has4 (qstr::sound_scourge_sight_wav,
	                  qstr::sound_scourge_tailswng_wav,
	                  qstr::sound_scourge_walk_wav,
	                  qstr::sound_shambler_smack_wav);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_weapons_rocket1i_wav, qstr::empty, qstr::empty, qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::hipnotic);
	if (!QI (t0))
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
	// precache_model2("progs/scor.mdl");
	bi::precache_model2 (qstr::progs_scor_mdl);
	// precache_model2("progs/h_scourg.mdl");
	bi::precache_model2 (qstr::progs_h_scourg_mdl);
	// precache_model2("progs/laser.mdl");
	bi::precache_model2 (qstr::progs_laser_mdl);
	// precache_model2("progs/s_light.mdl");
	bi::precache_model2 (qstr::progs_s_light_mdl);
	// precache_model2("progs/spike.mdl");
	bi::precache_model2 (qstr::progs_spike_mdl);
	// precache_sound("misc/null.wav");
	bi::precache_sound (qstr::misc_null_wav);
	// precache_sound("scourge/idle.wav");
	bi::precache_sound (qstr::scourge_idle_wav);
	// precache_sound("scourge/pain.wav");
	bi::precache_sound (qstr::scourge_pain_wav);
	// precache_sound("scourge/pain2.wav");
	bi::precache_sound (qstr::scourge_pain2_wav);
	// precache_sound("scourge/sight.wav");
	bi::precache_sound (qstr::scourge_sight_wav);
	// precache_sound("scourge/tailswng.wav");
	bi::precache_sound (qstr::scourge_tailswng_wav);
	// precache_sound("scourge/walk.wav");
	bi::precache_sound (qstr::scourge_walk_wav);
	// precache_sound2("shambler/smack.wav");
	bi::precache_sound2 (qstr::shambler_smack_wav);
	// precache_sound2("weapons/rocket1i.wav");
	bi::precache_sound2 (qstr::weapons_rocket1i_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/scor.mdl");
	bi::setmodel (self, qstr::progs_scor_mdl);
	// setsize(self, '-32 -32 -24', '32 32 24');
	bi::setsize (self, glm::vec3 (-32.0f, -32.0f, -24.0f), glm::vec3 (32.0f, 32.0f, 24.0f));
	// self.health = 300;
	self.set (&qfields::health, 300.0f);
	// self.th_stand = scourge_stand1;
	self.set (&qfields::th_stand, G->scourge_stand1);
	// self.th_walk = scourge_walk1;
	self.set (&qfields::th_walk, G->scourge_walk1);
	// self.th_run = scourge_run1;
	self.set (&qfields::th_run, G->scourge_run1);
	// self.th_pain = scourge_pain;
	self.set (&qfields::th_pain, G->scourge_pain);
	// self.th_die = scourge_die;
	self.set (&qfields::th_die, G->scourge_die);
	// self.th_melee = scourge_melee;
	self.set (&qfields::th_melee, G->scourge_melee);
	// self.th_missile = scourge_atk1;
	self.set (&qfields::th_missile, G->scourge_atk1);
	// self.yaw_speed = 60;
	self.set (&qfields::yaw_speed, 60.0f);
	// self.attack_state = AS_DODGING;
	self.set (&qfields::attack_state, G->AID_LAVA_NAILS_);
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// self.duration = time;
	self.set (&qfields::duration, G->time);
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ScourgeCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ScourgeCheckAttack (game::self ());
}
void SCOURGE_FireSpikes ()
{
	float* const qg = qcvm->globals;
	qc::SCOURGE_FireSpikes (F (OFS_PARM0));
	QCPP_DONEG ();
}
void Attack_With_Tail ()
{
	float* const qg = qcvm->globals;
	qc::Attack_With_Tail ();
	QCPP_DONEG ();
}
void scourge_think ()
{
	float* const qg = qcvm->globals;
	qc::scourge_think (game::self ());
	QCPP_DONEG ();
}
void ai_right ()
{
	float* const qg = qcvm->globals;
	qc::ai_right (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ai_left ()
{
	float* const qg = qcvm->globals;
	qc::ai_left (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void scourge_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand1 ();
	QCPP_DONEG ();
}
void scourge_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand2 ();
	QCPP_DONEG ();
}
void scourge_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand3 ();
	QCPP_DONEG ();
}
void scourge_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand4 ();
	QCPP_DONEG ();
}
void scourge_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand5 ();
	QCPP_DONEG ();
}
void scourge_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand6 ();
	QCPP_DONEG ();
}
void scourge_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand7 ();
	QCPP_DONEG ();
}
void scourge_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand8 ();
	QCPP_DONEG ();
}
void scourge_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand9 ();
	QCPP_DONEG ();
}
void scourge_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand10 ();
	QCPP_DONEG ();
}
void scourge_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand11 ();
	QCPP_DONEG ();
}
void scourge_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_stand12 ();
	QCPP_DONEG ();
}
void scourge_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_walk1 ();
	QCPP_DONEG ();
}
void scourge_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_walk2 ();
	QCPP_DONEG ();
}
void scourge_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_walk3 ();
	QCPP_DONEG ();
}
void scourge_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_walk4 ();
	QCPP_DONEG ();
}
void scourge_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_walk5 ();
	QCPP_DONEG ();
}
void scourge_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_walk6 ();
	QCPP_DONEG ();
}
void scourge_run1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_run1 ();
	QCPP_DONEG ();
}
void scourge_run2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_run2 ();
	QCPP_DONEG ();
}
void scourge_run3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_run3 ();
	QCPP_DONEG ();
}
void scourge_run4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_run4 ();
	QCPP_DONEG ();
}
void scourge_run5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_run5 ();
	QCPP_DONEG ();
}
void scourge_run6 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_run6 ();
	QCPP_DONEG ();
}
void scourge_strafeleft1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_strafeleft1 (game::self ());
	QCPP_DONEG ();
}
void scourge_strafeleft2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_strafeleft2 (game::self ());
	QCPP_DONEG ();
}
void scourge_strafeleft3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_strafeleft3 (game::self ());
	QCPP_DONEG ();
}
void scourge_strafeleft4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_strafeleft4 (game::self ());
	QCPP_DONEG ();
}
void scourge_strafeleft5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_strafeleft5 (game::self ());
	QCPP_DONEG ();
}
void scourge_strafeleft6 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_strafeleft6 (game::self ());
	QCPP_DONEG ();
}
void scourge_straferight1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_straferight1 (game::self ());
	QCPP_DONEG ();
}
void scourge_straferight2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_straferight2 (game::self ());
	QCPP_DONEG ();
}
void scourge_straferight3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_straferight3 (game::self ());
	QCPP_DONEG ();
}
void scourge_straferight4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_straferight4 (game::self ());
	QCPP_DONEG ();
}
void scourge_straferight5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_straferight5 (game::self ());
	QCPP_DONEG ();
}
void scourge_straferight6 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_straferight6 (game::self ());
	QCPP_DONEG ();
}
void scourge_turn1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_turn1 (game::self ());
	QCPP_DONEG ();
}
void scourge_turn2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_turn2 (game::self ());
	QCPP_DONEG ();
}
void scourge_turn3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_turn3 (game::self ());
	QCPP_DONEG ();
}
void scourge_turn4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_turn4 (game::self ());
	QCPP_DONEG ();
}
void scourge_turn5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_turn5 (game::self ());
	QCPP_DONEG ();
}
void scourge_turn6 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_turn6 (game::self ());
	QCPP_DONEG ();
}
void scourge_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_atk1 ();
	QCPP_DONEG ();
}
void scourge_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_atk2 ();
	QCPP_DONEG ();
}
void scourge_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_atk3 ();
	QCPP_DONEG ();
}
void scourge_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_atk4 ();
	QCPP_DONEG ();
}
void scourge_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_atk5 ();
	QCPP_DONEG ();
}
void scourge_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_atk6 ();
	QCPP_DONEG ();
}
void scourge_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_atk7 ();
	QCPP_DONEG ();
}
void scourge_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_atk8 ();
	QCPP_DONEG ();
}
void scourge_melee1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee1 (game::self ());
	QCPP_DONEG ();
}
void scourge_melee2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee2 (game::self ());
	QCPP_DONEG ();
}
void scourge_melee3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee3 (game::self ());
	QCPP_DONEG ();
}
void scourge_melee4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee4 (game::self ());
	QCPP_DONEG ();
}
void scourge_melee5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee5 (game::self ());
	QCPP_DONEG ();
}
void scourge_melee6 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee6 (game::self ());
	QCPP_DONEG ();
}
void scourge_melee7 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee7 ();
	QCPP_DONEG ();
}
void scourge_melee8 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee8 (game::self ());
	QCPP_DONEG ();
}
void scourge_melee9 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee9 (game::self ());
	QCPP_DONEG ();
}
void scourge_melee10 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee10 (game::self ());
	QCPP_DONEG ();
}
void scourge_melee11 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee11 (game::self ());
	QCPP_DONEG ();
}
void scourge_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_pain1 (game::self ());
	QCPP_DONEG ();
}
void scourge_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_pain2 ();
	QCPP_DONEG ();
}
void scourge_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_pain3 ();
	QCPP_DONEG ();
}
void scourge_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_pain4 ();
	QCPP_DONEG ();
}
void scourge_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_pain5 ();
	QCPP_DONEG ();
}
void scourge_pain ()
{
	float* const qg = qcvm->globals;
	qc::scourge_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ScourgeDrop ()
{
	float* const qg = qcvm->globals;
	qc::ScourgeDrop ();
	QCPP_DONEG ();
}
void scourge_die1 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_die1 (game::self ());
	QCPP_DONEG ();
}
void scourge_die2 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_die2 ();
	QCPP_DONEG ();
}
void scourge_die3 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_die3 ();
	QCPP_DONEG ();
}
void scourge_die4 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_die4 ();
	QCPP_DONEG ();
}
void scourge_die5 ()
{
	float* const qg = qcvm->globals;
	qc::scourge_die5 ();
	QCPP_DONEG ();
}
void scourge_die ()
{
	float* const qg = qcvm->globals;
	qc::scourge_die ();
	QCPP_DONEG ();
}
void scourge_melee ()
{
	float* const qg = qcvm->globals;
	qc::scourge_melee (game::self ());
	QCPP_DONEG ();
}
void ScourgeTriggerThink ()
{
	float* const qg = qcvm->globals;
	qc::ScourgeTriggerThink (game::self ());
	QCPP_DONEG ();
}
void ScourgeTriggerTouch ()
{
	float* const qg = qcvm->globals;
	qc::ScourgeTriggerTouch ();
	QCPP_DONEG ();
}
void monster_scourge ()
{
	float* const qg = qcvm->globals;
	qc::monster_scourge (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
