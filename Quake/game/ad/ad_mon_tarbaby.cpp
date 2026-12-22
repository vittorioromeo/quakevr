// ad_mon_tarbaby.cpp -- the game code of QuakeC's ad/ad_mon_tarbaby.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_tarbaby.h"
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
constexpr int origin_z = 12;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_tbaby_standframe = 12712;
constexpr int ad_tbaby_stand1 = 12713;
constexpr int ad_tbaby_hang1 = 12714;
constexpr int ad_tbaby_walkframe = 12715;
constexpr int ad_tbaby_walk1 = 12716;
constexpr int ad_tbaby_runframe = 12717;
constexpr int ad_tbaby_run1 = 12718;
constexpr int ad_Tar_JumpTouch = 12719;
constexpr int ad_tbaby_fly1 = 12720;
constexpr int ad_tbaby_fly2 = 12721;
constexpr int ad_tbaby_fly3 = 12722;
constexpr int ad_tbaby_fly4 = 12723;
constexpr int ad_tbaby_jump1 = 12724;
constexpr int ad_tbaby_jump2 = 12725;
constexpr int ad_tbaby_jump3 = 12726;
constexpr int ad_tbaby_jump4 = 12727;
constexpr int ad_tbaby_jump5 = 12728;
constexpr int ad_tbaby_jump6 = 12729;
constexpr int ad_tbaby_pain = 12730;
constexpr int ad_tbaby_finished = 12731;
constexpr int ad_tbaby_explode = 12732;
constexpr int ad_tbaby_die1 = 12733;
constexpr int ad_tbaby_finaldeath = 12734;
constexpr int ad_tbaby_die = 12735;
constexpr int ad_monster_tarbaby = 12736;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blob_death1_wav {62050}; // "blob/death1.wav"
constexpr game::StrImm blob_hit1_wav {62045}; // "blob/hit1.wav"
constexpr game::StrImm blob_land1_wav {62046}; // "blob/land1.wav"
constexpr game::StrImm blob_sight1_wav {53641}; // "blob/sight1.wav"
constexpr game::StrImm progs_mon_tarbaby_mdl {68851}; // "progs/mon_tarbaby.mdl"
constexpr game::StrImm was_slimed_by_a_spawn_nl {56665}; // " was slimed by a Spawn\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_tarbaby.qc:30
void ad_tbaby_standframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_standframe);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E (G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	// if (self.ad_walkframe == 4 || self.ad_walkframe == 7)
	t0 = E (G->self)->ad_walkframe == 4.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->ad_walkframe == 7.0f;
	}
	if (t0 || t1)
	{
		// self.nextthink = 0.1 + random()*0.3;
		t0 = qbi::random () * 0.300000012f;
		game::self ().set (&qfields::nextthink, 0.100000001f + t0);
		// else self.nextthink = time + 0.1;
	}
	else
	{
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = ad_tbaby_standframe;
	}
	game::self ().set (&qfields::think, G->ad_tbaby_standframe);
	// if (self.ad_walkframe < 5) self.frame = $walk1 + self.ad_walkframe;
	if (E (G->self)->ad_walkframe < 5.0f)
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_walkframe);
		// else self.frame = $walk1 + (7-self.ad_walkframe);
	}
	else
	{
		game::self ().set (&qfields::frame, 7.0f - E (G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe >= 8) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe >= 8.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// ad_ai_stand();
	qc::ad_ai_stand ();
	// }
}

// ad/ad_mon_tarbaby.qc:50
void ad_tbaby_stand1 ()
{
	const FnFrame frame (fnum::ad_tbaby_stand1);
	// void() ad_tbaby_stand1 = { self.ad_walkframe = 0; ad_tbaby_standframe(); }
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_tbaby_standframe ();
}

// ad/ad_mon_tarbaby.qc:52
void ad_tbaby_hang1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_hang1);
	// void() ad_tbaby_hang1 =[$walk1, ad_tbaby_hang1] {ad_ai_stand();};
	game::self ().state (0.0f, G->ad_tbaby_hang1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_tarbaby.qc:58
void ad_tbaby_walkframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_walkframe);
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E (G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_tbaby_walkframe;
	game::self ().set (&qfields::think, G->ad_tbaby_walkframe);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.frame = $walk1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe < 11) ad_ai_turn();
	if (E (G->self)->ad_walkframe < 11.0f)
	{
		qc::ad_ai_turn ();
		// else ad_ai_walk(2);
	}
	else
	{
		qc::ad_ai_walk (2.0f);
		// if (self.ad_walkframe >= 25) self.ad_walkframe = 0;
	}
	if (E (G->self)->ad_walkframe >= 25.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// };
}

// ad/ad_mon_tarbaby.qc:77
void ad_tbaby_walk1 ()
{
	const FnFrame frame (fnum::ad_tbaby_walk1);
	// void() ad_tbaby_walk1 = { self.ad_walkframe = 0; ad_tbaby_walkframe(); }
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_tbaby_walkframe ();
}

// ad/ad_mon_tarbaby.qc:83
void ad_tbaby_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_runframe);
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E (G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_tbaby_runframe;
	game::self ().set (&qfields::think, G->ad_tbaby_runframe);
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 25.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe < 11) ad_ai_face();
	if (E (G->self)->ad_walkframe < 11.0f)
	{
		qc::ad_ai_face (game::self ());
		// else ad_ai_run(2);
	}
	else
	{
		qc::ad_ai_run (2.0f);
		// if (self.ad_walkframe >= 25) self.ad_walkframe = 0;
	}
	if (E (G->self)->ad_walkframe >= 25.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// };
}

// ad/ad_mon_tarbaby.qc:100
void ad_tbaby_run1 ()
{
	const FnFrame frame (fnum::ad_tbaby_run1);
	// void() ad_tbaby_run1 = { self.ad_walkframe = 0; ad_tbaby_runframe(); }
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_tbaby_runframe ();
}

// ad/ad_mon_tarbaby.qc:106
void ad_Tar_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Tar_JumpTouch);
	float ad_ldmg, t0, t1;
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E (G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	// if (other.takedamage && other.classname != self.classname) {
	t0 = E (G->other)->takedamage;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SNE (E (G->other)->classname, E (G->self)->classname);
	}
	if (t0 && t1)
	{
		// if ( vlen(self.velocity) > 400 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 400.0f;
		if (QI (t0))
		{
			// ad_ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random ();
			ad_ldmg = 10.0f + t0;
			// if (other.flags & ad_FL_CLIENT && self.ad_poisonous) {
			t0 = (float)((int)E (G->other)->flags & (int)G->FL_CLIENT_);
			if (t0 && E (G->self)->ad_poisonous)
			{
				// if (other.ad_poisoned) ad_T_Damage (other, self, self, ad_ldmg * 0.25, ad_DAMARMOR);
				if (E (G->other)->ad_poisoned != 0.0f)
				{
					qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg * 0.25f, G->TRUE_);
					// else ad_PoisonDeBuff(other);
				}
				else
				{
					qc::ad_PoisonDeBuff (G->other);
					// else ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
				}
			}
			else
			{
				qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
				// sound (self, ad_CHAN_WEAPON, "blob/hit1.wav", 1, ad_ATTN_NORM);
			}
			qc::sound (G->self, G->TRUE_, qstr::blob_hit1_wav, 1.0f, G->TRUE_);
		}
		// else sound (self, ad_CHAN_WEAPON, "blob/land1.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::blob_land1_wav, 1.0f, G->TRUE_);
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = ad_SUB_Null;
			game::self ().set (&qfields::touch, G->ad_SUB_Null);
			// self.think = self.ad_th_run;
			game::self ().set (&qfields::think, E (G->self)->ad_th_run);
			// self.movetype = ad_MOVETYPE_STEP;
			game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return; // not on ground yet
		return;
	}
	// self.touch = ad_SUB_Null;
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// if (self.spawnflags & ad_MON_TARBYLESSJUMP) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (random() > ad_skill / 5) self.think =  self.ad_th_run;
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) > (G->ad_skill / 5.0f))
		{
			game::self ().set (&qfields::think, E (G->self)->ad_th_run);
			// else self.think = self.ad_th_jump;
		}
		else
		{
			game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			// else self.think = self.ad_th_jump;
		}
	}
	else
	{
		game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
		// self.nextthink = time + 0.1;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_tarbaby.qc:155
void ad_tbaby_fly1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_fly1);
	// void() ad_tbaby_fly1 =[$fly1, ad_tbaby_fly2] {};
	game::self ().state (56.0f, G->ad_tbaby_fly2);
}

// ad/ad_mon_tarbaby.qc:156
void ad_tbaby_fly2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_fly2);
	// void() ad_tbaby_fly2 =[$fly2, ad_tbaby_fly3] {};
	game::self ().state (57.0f, G->ad_tbaby_fly3);
}

// ad/ad_mon_tarbaby.qc:157
void ad_tbaby_fly3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_fly3);
	// void() ad_tbaby_fly3 =[$fly3, ad_tbaby_fly4] {};
	game::self ().state (58.0f, G->ad_tbaby_fly4);
}

// ad/ad_mon_tarbaby.qc:158
void ad_tbaby_fly4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_fly4);
	// void() ad_tbaby_fly4 =[$fly4, ad_tbaby_fly1] {
	game::self ().state (59.0f, G->ad_tbaby_fly1);
	// self.cnt = self.cnt + 1;
	game::self ().set (&qfields::cnt, E (G->self)->cnt + 1.0f);
	// if (self.cnt == 4) self.ad_th_jumpexit();
	if (E (G->self)->cnt == 4.0f)
	{
		QCALLD (E (G->self)->ad_th_jumpexit);
	}
	// };
}

// ad/ad_mon_tarbaby.qc:164
void ad_tbaby_jump1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_jump1);
	// void() ad_tbaby_jump1 =[$jump1, ad_tbaby_jump2] {ad_ai_face();};
	self.state (50.0f, G->ad_tbaby_jump2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_tarbaby.qc:165
void ad_tbaby_jump2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_jump2);
	// void() ad_tbaby_jump2 =[$jump2, ad_tbaby_jump3] {ad_ai_face();};
	self.state (51.0f, G->ad_tbaby_jump3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_tarbaby.qc:166
void ad_tbaby_jump3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_jump3);
	// void() ad_tbaby_jump3 =[$jump3, ad_tbaby_jump4] {ad_ai_face();};
	self.state (52.0f, G->ad_tbaby_jump4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_tarbaby.qc:167
void ad_tbaby_jump4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_jump4);
	// void() ad_tbaby_jump4 =[$jump4, ad_tbaby_jump5] {ad_ai_face();};
	self.state (53.0f, G->ad_tbaby_jump5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_tarbaby.qc:168
void ad_tbaby_jump5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_jump5);
	int t0, t1;
	// void() ad_tbaby_jump5 =[$jump5, ad_tbaby_jump6]
	self.state (54.0f, G->ad_tbaby_jump6);
	// self.movetype = ad_MOVETYPE_BOUNCE;
	self.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// self.touch = ad_Tar_JumpTouch;
	self.set (&qfields::touch, G->ad_Tar_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.origin_z = self.origin_z + 1;
	QSETF (self, fld::origin_z, 547797, self->origin.z + 1.0f);
	// self.velocity = v_forward * 600 + '0 0 200';
	self.set (&qfields::velocity, (G->v_forward * 600.0f) + glm::vec3 (0.0f, 0.0f, 200.0f));
	// self.velocity_z = self.velocity_z + random()*150;
	t0 = QI (self->velocity.z);
	t1 = QI (qbi::random () * 150.0f);
	t0 = QI (QF (t0) + QF (t1));
	QSETF (self, fld::velocity_z, 547807, QF (t0));
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI (self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF (t0));
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// };
}

// ad/ad_mon_tarbaby.qc:179
void ad_tbaby_jump6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_jump6);
	// void() ad_tbaby_jump6 =[$jump6, ad_tbaby_fly1] {};
	game::self ().state (55.0f, G->ad_tbaby_fly1);
}

// ad/ad_mon_tarbaby.qc:185
void ad_tbaby_pain (Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_pain);
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E (G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (game::self (), ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E (G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_tarbaby.qc:200
void ad_tbaby_finished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_finished);
	// if (self.healamount > 0) ad_DropHealthpack();
	if (self->healamount > 0.0f)
	{
		qc::ad_DropHealthpack (self);
	}
	// ad_entity_hide(self);
	qc::ad_entity_hide (self);
	// };
}

// ad/ad_mon_tarbaby.qc:210
void ad_tbaby_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_explode);
	glm::vec3 v0, v1;
	// self.deadflag = ad_DEAD_FINISHED;
	game::self ().set (&qfields::deadflag, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	// sound (self, ad_CHAN_BODY, self.ad_death_sound, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, game::Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E (G->self)->origin;
	v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TAREXPLOSION); // Hard coded explosion
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	// if (!ad_ext_dppart) ad_SpawnExplosion(ad_EXPLODE_SMALL, self.origin, ad_SOUND_REXP3);
	if (!QI (G->ad_ext_dppart))
	{
		qc::ad_SpawnExplosion (G->TRUE_, E (G->self)->origin, game::Str (G->ad_SOUND_REXP3));
		// else sound(self, ad_CHAN_WEAPON, ad_SOUND_REXP3, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, game::Str (G->ad_SOUND_REXP3), 1.0f, G->TRUE_);
		// ad_tbaby_finished();
	}
	qc::ad_tbaby_finished (game::self ());
	// };
}

// ad/ad_mon_tarbaby.qc:236
void ad_tbaby_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_die1);
	// self.deadflag = ad_DEAD_EXPLODE;
	self.set (&qfields::deadflag, G->AID_LAVA_NAILS_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.frame = $exp;
	self.set (&qfields::frame, 60.0f);
	// self.think = ad_tbaby_explode;
	self.set (&qfields::think, G->ad_tbaby_explode);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_tarbaby.qc:250
void ad_tbaby_finaldeath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_finaldeath);
	// if (self.deadflag == ad_DEAD_DEAD) ad_tbaby_die1();
	if (E (G->self)->deadflag == G->VR_ATT_DAGGER_)
	{
		qc::ad_tbaby_die1 (game::self ());
		// };
		return;
	}
	// else if (self.deadflag == ad_DEAD_EXPLODE) ad_tbaby_explode();
	if (E (G->self)->deadflag == G->AID_LAVA_NAILS_)
	{
		qc::ad_tbaby_explode ();
		// };
		return;
	}
	// else ad_tbaby_finished();
	qc::ad_tbaby_finished (game::self ());
	// };
}

// ad/ad_mon_tarbaby.qc:262
void ad_tbaby_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// ad_tbaby_finaldeath();
	qc::ad_tbaby_finaldeath ();
	// };
}

// ad/ad_mon_tarbaby.qc:273
void ad_monster_tarbaby ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_tarbaby);
	float t0;
	int t1;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_tarbaby.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_tarbaby_mdl);
	// self.ad_headmdl = ad_string_null;
	game::self ().set (&qfields::ad_headmdl, G->ad_string_null);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.ad_idle_sound = "blob/sight1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::blob_sight1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// self.ad_sight_sound = self.ad_idle_sound;
	game::self ().set (&qfields::ad_sight_sound, E (G->self)->ad_idle_sound);
	// self.ad_pain_sound = self.ad_idle_sound;
	game::self ().set (&qfields::ad_pain_sound, E (G->self)->ad_idle_sound);
	// self.ad_death_sound = "blob/death1.wav";
	game::self ().set (&qfields::ad_death_sound, qstr::blob_death1_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (E (G->self)->ad_death_sound);
	// precache_sound ("blob/hit1.wav");
	bi::precache_sound (qstr::blob_hit1_wav);
	// precache_sound ("blob/land1.wav");
	bi::precache_sound (qstr::blob_land1_wav);
	// if (self.healamount > 0) ad_CacheHealthpacks();
	if (E (G->self)->healamount > 0.0f)
	{
		qc::ad_CacheHealthpacks ();
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = ad_HP_MONTARBABY;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_TD_FROM_);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	game::self ().set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;
	game::self ().set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_deathstring = " was slimed by a Spawn\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_slimed_by_a_spawn_nl);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_TARBABY;
	if (E (G->self)->ad_death_dmg < 1.0f)
	{
		game::self ().set (&qfields::ad_death_dmg, G->TOOCLOSE_CHARMER_DISTANCE_);
	}
	// if (self.ad_poisonous < 1) self.ad_poisonous = ad_FALSE;
	if (E (G->self)->ad_poisonous < 1.0f)
	{
		game::self ().set (&qfields::ad_poisonous, 0.0f);
		// else { self.ad_poisonous = ad_TRUE; self.ad_exactskin = 2; }
	}
	else
	{
		game::self ().set (&qfields::ad_poisonous, G->TRUE_);
		game::self ().set (&qfields::ad_exactskin, 2.0f);
		// self.ad_resist_shells = self.ad_resist_nails = 0;
	}
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_SpawnCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_SpawnCheckAttack);
	// self.ad_th_stand = ad_tbaby_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_tbaby_stand1);
	// self.ad_th_walk = ad_tbaby_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_tbaby_walk1);
	// self.ad_th_run = ad_tbaby_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_tbaby_run1);
	// self.ad_th_jump = ad_tbaby_jump1;
	game::self ().set (&qfields::ad_th_jump, G->ad_tbaby_jump1);
	// self.ad_th_jumpexit = ad_tbaby_jump5;
	game::self ().set (&qfields::ad_th_jumpexit, G->ad_tbaby_jump5);
	// self.ad_th_melee = ad_tbaby_jump1;
	game::self ().set (&qfields::ad_th_melee, G->ad_tbaby_jump1);
	// self.ad_th_pain = ad_tbaby_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_tbaby_pain);
	// self.ad_th_die = ad_tbaby_die;
	game::self ().set (&qfields::ad_th_die, G->ad_tbaby_die);
	// self.ad_classtype = ad_CT_MONSPAWN;
	game::self ().set (&qfields::ad_classtype, G->CHARMED_RADIUS_);
	// self.ad_classgroup = ad_CG_SPAWN;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_SPAWN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// if (self.ad_randomized > 0) {
	if (E (G->self)->ad_randomized > 0.0f)
	{
		// self.nextthink = time + 0.1 + (random()*0.2);
		t0 = G->time + 0.100000001f;
		t1 = QI (qbi::random () * 0.200000003f);
		t0 = t0 + QF (t1);
		game::self ().set (&qfields::nextthink, t0);
		// self.think = ad_monster_start;
		game::self ().set (&qfields::think, G->ad_monster_start);
		// };
		return;
	}
	// else ad_monster_start();
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_tbaby_standframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_standframe ();
	QCPP_DONEG ();
}
void ad_tbaby_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_stand1 ();
	QCPP_DONEG ();
}
void ad_tbaby_hang1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_hang1 ();
	QCPP_DONEG ();
}
void ad_tbaby_walkframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_walkframe ();
	QCPP_DONEG ();
}
void ad_tbaby_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_walk1 ();
	QCPP_DONEG ();
}
void ad_tbaby_runframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_runframe ();
	QCPP_DONEG ();
}
void ad_tbaby_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_run1 ();
	QCPP_DONEG ();
}
void ad_Tar_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_Tar_JumpTouch ();
	QCPP_DONEG ();
}
void ad_tbaby_fly1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_fly1 ();
	QCPP_DONEG ();
}
void ad_tbaby_fly2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_fly2 ();
	QCPP_DONEG ();
}
void ad_tbaby_fly3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_fly3 ();
	QCPP_DONEG ();
}
void ad_tbaby_fly4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_fly4 ();
	QCPP_DONEG ();
}
void ad_tbaby_jump1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_jump1 (game::self ());
	QCPP_DONEG ();
}
void ad_tbaby_jump2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_jump2 (game::self ());
	QCPP_DONEG ();
}
void ad_tbaby_jump3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_jump3 (game::self ());
	QCPP_DONEG ();
}
void ad_tbaby_jump4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_jump4 (game::self ());
	QCPP_DONEG ();
}
void ad_tbaby_jump5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_jump5 (game::self ());
	QCPP_DONEG ();
}
void ad_tbaby_jump6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_jump6 ();
	QCPP_DONEG ();
}
void ad_tbaby_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_tbaby_finished ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_finished (game::self ());
	QCPP_DONEG ();
}
void ad_tbaby_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_explode ();
	QCPP_DONEG ();
}
void ad_tbaby_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_die1 (game::self ());
	QCPP_DONEG ();
}
void ad_tbaby_finaldeath ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_finaldeath ();
	QCPP_DONEG ();
}
void ad_tbaby_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_tbaby_die ();
	QCPP_DONEG ();
}
void ad_monster_tarbaby ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_tarbaby ();
	QCPP_DONEG ();
}
} // namespace qct
