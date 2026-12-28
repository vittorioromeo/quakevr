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

// hip_mon_scrge.qc:181
static void scourge_walk1_act (Ent)
{
	QCPP_VM ();
	// void()   scourge_walk1   =[ $walk1.asc , scourge_walk2   ] {
	float t0;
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

// hip_mon_scrge.qc:193
static void scourge_run1_act (Ent)
{
	QCPP_VM ();
	// void()   scourge_run1 =[ $walk1.asc  , scourge_run2 ] {
	float t0;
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

// hip_mon_scrge.qc:226
static void scourge_atk1_act (Ent self)
{
	QCPP_VM ();
	// void()   scourge_atk1 =[ $shoot1.asc,   scourge_atk2 ]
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
static void scourge_atk2_act (Ent self)
{
	QCPP_VM ();
	// void()   scourge_atk2 =[ $shoot2.asc,   scourge_atk3 ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-56);
	qc::SCOURGE_FireSpikes (-56.0f);
	// };
}

// hip_mon_scrge.qc:238
static void scourge_atk3_act (Ent self)
{
	QCPP_VM ();
	// void()   scourge_atk3 =[ $shoot1.asc,   scourge_atk4 ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-40);
	qc::SCOURGE_FireSpikes (-40.0f);
	// };
}

// hip_mon_scrge.qc:243
static void scourge_atk4_act (Ent self)
{
	QCPP_VM ();
	// void()   scourge_atk4 =[ $shoot2.asc,   scourge_atk5 ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(56);
	qc::SCOURGE_FireSpikes (56.0f);
	// };
}

// hip_mon_scrge.qc:248
static void scourge_atk5_act (Ent self)
{
	QCPP_VM ();
	// void()   scourge_atk5 =[ $shoot1.asc,   scourge_atk6 ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(40);
	qc::SCOURGE_FireSpikes (40.0f);
	// };
}

// hip_mon_scrge.qc:253
static void scourge_atk6_act (Ent self)
{
	QCPP_VM ();
	// void()   scourge_atk6 =[ $shoot2.asc,   scourge_atk7 ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-56);
	qc::SCOURGE_FireSpikes (-56.0f);
	// };
}

// hip_mon_scrge.qc:258
static void scourge_atk7_act (Ent self)
{
	QCPP_VM ();
	// void()   scourge_atk7 =[ $shoot1.asc,   scourge_atk8 ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-40);
	qc::SCOURGE_FireSpikes (-40.0f);
	// };
}

// hip_mon_scrge.qc:263
static void scourge_atk8_act (Ent self)
{
	QCPP_VM ();
	// void()   scourge_atk8 =[ $shoot2.asc,   scourge_run1 ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(56);
	qc::SCOURGE_FireSpikes (56.0f);
	// SUB_AttackFinished (4*random());
	qc::SUB_AttackFinished (self, 4.0f * qbi::random ());
	// };
}

// hip_mon_scrge.qc:274
static void scourge_melee5_act (Ent self)
{
	QCPP_VM ();
	// void()   scourge_melee5 =[ $sting5.asc,   scourge_melee6 ]
	// sound(self, CHAN_WEAPON, "scourge/tailswng.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::scourge_tailswng_wav, 1.0f, G->TRUE_);
	// ai_charge(3);
	qc::ai_charge (self, 3.0f);
	// };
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
	game::playFrame (G->scourge_pain1, self);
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
	game::playFrame (G->scourge_die1, self);
	// };
}

// hip_mon_scrge.qc:364
void scourge_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::scourge_melee);
	// scourge_melee1();
	game::playFrame (G->scourge_melee1, self);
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
				game::playFrame (G->scourge_strafeleft1);
				// else
				// scourge_straferight1();
			}
			else
			{
				game::playFrame (G->scourge_straferight1);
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

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_hip_mon_scrge[] = {
	// hip_mon_scrge.qc:168
	{fnum::scourge_stand1, 0, fnum::scourge_stand2, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand1.asc
	{fnum::scourge_stand2, 1, fnum::scourge_stand3, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand2.asc
	{fnum::scourge_stand3, 2, fnum::scourge_stand4, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand3.asc
	{fnum::scourge_stand4, 3, fnum::scourge_stand5, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand4.asc
	{fnum::scourge_stand5, 4, fnum::scourge_stand6, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand5.asc
	{fnum::scourge_stand6, 5, fnum::scourge_stand7, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand6.asc
	{fnum::scourge_stand7, 6, fnum::scourge_stand8, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand7.asc
	{fnum::scourge_stand8, 7, fnum::scourge_stand9, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand8.asc
	{fnum::scourge_stand9, 8, fnum::scourge_stand10, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand9.asc
	{fnum::scourge_stand10, 9, fnum::scourge_stand11, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand10.asc
	{fnum::scourge_stand11, 10, fnum::scourge_stand12, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand11.asc
	{fnum::scourge_stand12, 11, fnum::scourge_stand1, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::ai_stand (); qc::scourge_think (game::self ()); }}, // $stand12.asc

	// hip_mon_scrge.qc:181
	{fnum::scourge_walk1, 12, fnum::scourge_walk2, scourge_walk1_act}, // $walk1.asc
	{fnum::scourge_walk2, 13, fnum::scourge_walk3, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk2.asc
	{fnum::scourge_walk3, 14, fnum::scourge_walk4, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk3.asc
	{fnum::scourge_walk4, 15, fnum::scourge_walk5, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk4.asc
	{fnum::scourge_walk5, 16, fnum::scourge_walk6, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk5.asc
	{fnum::scourge_walk6, 17, fnum::scourge_walk1, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk6.asc

	// hip_mon_scrge.qc:193
	{fnum::scourge_run1, 12, fnum::scourge_run2, scourge_run1_act}, // $walk1.asc
	{fnum::scourge_run2, 13, fnum::scourge_run3, [] (Ent self) { qc::scourge_think (self); qc::ai_run (14.0f); }}, // $walk2.asc
	{fnum::scourge_run3, 14, fnum::scourge_run4, [] (Ent) { qc::ai_run (14.0f); }}, // $walk3.asc
	{fnum::scourge_run4, 15, fnum::scourge_run5, [] (Ent) { qc::ai_run (14.0f); }}, // $walk4.asc
	{fnum::scourge_run5, 16, fnum::scourge_run6, [] (Ent) { qc::ai_run (14.0f); }}, // $walk5.asc
	{fnum::scourge_run6, 17, fnum::scourge_run1, [] (Ent) { qc::ai_run (14.0f); }}, // $walk6.asc

	// hip_mon_scrge.qc:205
	{fnum::scourge_strafeleft1, 12, fnum::scourge_strafeleft2, [] (Ent self) { self.set (&qfields::spawnsilent, 1.0f); qc::scourge_think (self); qc::ai_left (self, 20.0f); }}, // $walk1.asc
	{fnum::scourge_strafeleft2, 13, fnum::scourge_strafeleft3, [] (Ent self) { qc::ai_left (self, 20.0f); }}, // $walk2.asc
	{fnum::scourge_strafeleft3, 14, fnum::scourge_strafeleft4, [] (Ent self) { qc::ai_left (self, 20.0f); }}, // $walk3.asc
	{fnum::scourge_strafeleft4, 15, fnum::scourge_strafeleft5, [] (Ent self) { qc::ai_left (self, 14.0f); }}, // $walk4.asc
	{fnum::scourge_strafeleft5, 16, fnum::scourge_strafeleft6, [] (Ent self) { qc::ai_left (self, 14.0f); }}, // $walk5.asc
	{fnum::scourge_strafeleft6, 17, fnum::scourge_run1, [] (Ent self) { qc::ai_left (self, 14.0f); }}, // $walk6.asc

	// hip_mon_scrge.qc:212
	{fnum::scourge_straferight1, 12, fnum::scourge_straferight2, [] (Ent self) { self.set (&qfields::spawnsilent, 1.0f); qc::scourge_think (self); qc::ai_right (self, 20.0f); }}, // $walk1.asc
	{fnum::scourge_straferight2, 13, fnum::scourge_straferight3, [] (Ent self) { qc::ai_right (self, 20.0f); }}, // $walk2.asc
	{fnum::scourge_straferight3, 14, fnum::scourge_straferight4, [] (Ent self) { qc::ai_right (self, 20.0f); }}, // $walk3.asc
	{fnum::scourge_straferight4, 15, fnum::scourge_straferight5, [] (Ent self) { qc::ai_right (self, 14.0f); }}, // $walk4.asc
	{fnum::scourge_straferight5, 16, fnum::scourge_straferight6, [] (Ent self) { qc::ai_right (self, 14.0f); }}, // $walk5.asc
	{fnum::scourge_straferight6, 17, fnum::scourge_run1, [] (Ent self) { qc::ai_right (self, 14.0f); }}, // $walk6.asc

	// hip_mon_scrge.qc:219
	{fnum::scourge_turn1, 12, fnum::scourge_turn2, [] (Ent self) { self.set (&qfields::spawnsilent, 1.0f); qc::scourge_think (self); qc::ai_turn_in_place (self); }}, // $walk1.asc
	{fnum::scourge_turn2, 13, fnum::scourge_turn3, [] (Ent self) { qc::ai_turn_in_place (self); }}, // $walk2.asc
	{fnum::scourge_turn3, 14, fnum::scourge_turn4, [] (Ent self) { qc::ai_turn_in_place (self); }}, // $walk3.asc
	{fnum::scourge_turn4, 15, fnum::scourge_turn5, [] (Ent self) { qc::ai_turn_in_place (self); }}, // $walk4.asc
	{fnum::scourge_turn5, 16, fnum::scourge_turn6, [] (Ent self) { qc::ai_turn_in_place (self); }}, // $walk5.asc
	{fnum::scourge_turn6, 17, fnum::scourge_turn1, [] (Ent self) { qc::ai_turn_in_place (self); }}, // $walk6.asc

	// hip_mon_scrge.qc:226
	{fnum::scourge_atk1, 18, fnum::scourge_atk2, scourge_atk1_act}, // $shoot1.asc
	{fnum::scourge_atk2, 19, fnum::scourge_atk3, scourge_atk2_act}, // $shoot2.asc
	{fnum::scourge_atk3, 18, fnum::scourge_atk4, scourge_atk3_act}, // $shoot1.asc
	{fnum::scourge_atk4, 19, fnum::scourge_atk5, scourge_atk4_act}, // $shoot2.asc
	{fnum::scourge_atk5, 18, fnum::scourge_atk6, scourge_atk5_act}, // $shoot1.asc
	{fnum::scourge_atk6, 19, fnum::scourge_atk7, scourge_atk6_act}, // $shoot2.asc
	{fnum::scourge_atk7, 18, fnum::scourge_atk8, scourge_atk7_act}, // $shoot1.asc
	{fnum::scourge_atk8, 19, fnum::scourge_run1, scourge_atk8_act}, // $shoot2.asc

	// hip_mon_scrge.qc:270
	{fnum::scourge_melee1, 20, fnum::scourge_melee2, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::scourge_think (self); qc::ai_charge (self, 3.0f); }}, // $sting1.asc
	{fnum::scourge_melee2, 21, fnum::scourge_melee3, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $sting2.asc
	{fnum::scourge_melee3, 22, fnum::scourge_melee4, [] (Ent self) { qc::ai_charge (self, 2.0f); }}, // $sting3.asc
	{fnum::scourge_melee4, 23, fnum::scourge_melee5, [] (Ent self) { qc::ai_charge (self, 2.0f); }}, // $sting4.asc
	{fnum::scourge_melee5, 24, fnum::scourge_melee6, scourge_melee5_act}, // $sting5.asc
	{fnum::scourge_melee6, 25, fnum::scourge_melee7, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $sting6.asc
	{fnum::scourge_melee7, 26, fnum::scourge_melee8, [] (Ent) { qc::Attack_With_Tail (); }}, // $sting7.asc
	{fnum::scourge_melee8, 27, fnum::scourge_melee9, [] (Ent self) { qc::ai_face (self); }}, // $sting8.asc
	{fnum::scourge_melee9, 28, fnum::scourge_melee10, [] (Ent self) { qc::ai_face (self); }}, // $sting9.asc
	{fnum::scourge_melee10, 29, fnum::scourge_melee11, [] (Ent self) { qc::ai_face (self); }}, // $sting10.asc
	{fnum::scourge_melee11, 30, fnum::scourge_run1, [] (Ent self) { QCPP_VM (); qc::ai_face (self); qc::SUB_CheckRefire (self, G->scourge_melee1); }}, // $sting11.asc

	// hip_mon_scrge.qc:291
	{fnum::scourge_pain1, 31, fnum::scourge_pain2, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::scourge_think (self); }}, // $pain1.asc
	{fnum::scourge_pain2, 32, fnum::scourge_pain3}, // $pain2.asc
	{fnum::scourge_pain3, 33, fnum::scourge_pain4}, // $pain3.asc
	{fnum::scourge_pain4, 34, fnum::scourge_pain5}, // $pain4.asc
	{fnum::scourge_pain5, 35, fnum::scourge_run1}, // $pain5.asc

	// hip_mon_scrge.qc:328
	{fnum::scourge_die1, 36, fnum::scourge_die2, [] (Ent self) { self.set (&qfields::spawnsilent, 0.0f); qc::scourge_think (self); }}, // $death1.asc
	{fnum::scourge_die2, 37, fnum::scourge_die3}, // $death2.asc
	{fnum::scourge_die3, 38, fnum::scourge_die4, [] (Ent) { qc::ScourgeDrop (); }}, // $death3.asc
	{fnum::scourge_die4, 39, fnum::scourge_die5}, // $death4.asc
	{fnum::scourge_die5, 40, fnum::scourge_die5}, // $death5.asc
};
// clang-format on
extern const game::FrameTable hip_mon_scrge_frames {frames_hip_mon_scrge, (int)Q_COUNTOF (frames_hip_mon_scrge)};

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
