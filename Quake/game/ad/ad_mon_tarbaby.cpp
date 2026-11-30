// ad_mon_tarbaby.cpp -- the game code of QuakeC's ad/ad_mon_tarbaby.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int touch = 42;
constexpr int movetype = 8;
constexpr int cnt = 519;
constexpr int origin_z = 12;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int flags = 76;
constexpr int deadflag = 61;
constexpr int origin = 10;
constexpr int takedamage = 59;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int solid = 9;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_deathstring = 3500;
constexpr int ad_death_dmg = 3499;
constexpr int ad_poisonous = 3098;
constexpr int ad_exactskin = 3383;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_jump = 3390;
constexpr int ad_th_jumpexit = 3391;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_tarbaby.qc:30
void ad_tbaby_standframe ()
{
	QCPP_ENTERF(12712, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath();
		QCPP_LEAVE(); return;
	}
	// if (self.ad_walkframe == 4 || self.ad_walkframe == 7)
	t0 = E(G->self)->ad_walkframe == 4.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->ad_walkframe == 7.0f;
	}
	if (t0 || t1)
	{
		// self.nextthink = 0.1 + random()*0.3;
		t0 = qbi::random() * 0.300000012f;
		QSETF(G->self, fld::nextthink, 547540, 0.100000001f + t0);
		// else self.nextthink = time + 0.1;
	}
	else
	{
		QSETF(G->self, fld::nextthink, 547544, G->time + 0.100000001f);
		// self.think = ad_tbaby_standframe;
	}
	QSETI(G->self, fld::think, 547546, G->ad_tbaby_standframe);
	// if (self.ad_walkframe < 5) self.frame = $walk1 + self.ad_walkframe;
	if (E(G->self)->ad_walkframe < 5.0f)
	{
		QSETF(G->self, fld::frame, 547552, E(G->self)->ad_walkframe);
		// else self.frame = $walk1 + (7-self.ad_walkframe);
	}
	else
	{
		QSETF(G->self, fld::frame, 547557, 7.0f - E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 547561, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe >= 8) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe >= 8.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 547566, 0.0f);
	}
	// ad_ai_stand();
	qc::ad_ai_stand();
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:50
void ad_tbaby_stand1 ()
{
	QCPP_ENTERF(12713, 3);
	// void() ad_tbaby_stand1 = { self.ad_walkframe = 0; ad_tbaby_standframe(); }
	QSETF(G->self, fld::ad_walkframe, 547570, 0.0f);
	qc::ad_tbaby_standframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:52
void ad_tbaby_hang1 ()
{
	QCPP_ENTERF(12714, 2);
	// void() ad_tbaby_hang1 =[$walk1, ad_tbaby_hang1] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_tbaby_hang1);
	QCPP_CALL(547575, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:58
void ad_tbaby_walkframe ()
{
	QCPP_ENTERF(12715, 3);
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath();
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 547583, G->time + 0.100000001f);
	// self.think = ad_tbaby_walkframe;
	QSETI(G->self, fld::think, 547585, G->ad_tbaby_walkframe);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.frame = $walk1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 547592, E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 547596, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe < 11) ad_ai_turn();
	if (E(G->self)->ad_walkframe < 11.0f)
	{
		qc::ad_ai_turn();
		// else ad_ai_walk(2);
	}
	else
	{
		qc::ad_ai_walk(2.0f);
		// if (self.ad_walkframe >= 25) self.ad_walkframe = 0;
	}
	if (E(G->self)->ad_walkframe >= 25.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 547608, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:77
void ad_tbaby_walk1 ()
{
	QCPP_ENTERF(12716, 3);
	// void() ad_tbaby_walk1 = { self.ad_walkframe = 0; ad_tbaby_walkframe(); }
	QSETF(G->self, fld::ad_walkframe, 547611, 0.0f);
	qc::ad_tbaby_walkframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:83
void ad_tbaby_runframe ()
{
	QCPP_ENTERF(12717, 3);
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath();
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 547621, G->time + 0.100000001f);
	// self.think = ad_tbaby_runframe;
	QSETI(G->self, fld::think, 547623, G->ad_tbaby_runframe);
	// self.frame = $run1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 547627, 25.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 547631, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe < 11) ad_ai_face();
	if (E(G->self)->ad_walkframe < 11.0f)
	{
		qc::ad_ai_face();
		// else ad_ai_run(2);
	}
	else
	{
		qc::ad_ai_run(2.0f);
		// if (self.ad_walkframe >= 25) self.ad_walkframe = 0;
	}
	if (E(G->self)->ad_walkframe >= 25.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 547643, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:100
void ad_tbaby_run1 ()
{
	QCPP_ENTERF(12718, 3);
	// void() ad_tbaby_run1 = { self.ad_walkframe = 0; ad_tbaby_runframe(); }
	QSETF(G->self, fld::ad_walkframe, 547646, 0.0f);
	qc::ad_tbaby_runframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:106
void ad_Tar_JumpTouch ()
{
	QCPP_ENTERF(12719, 3);
	float ad_ldmg, t0, t1;
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath();
		QCPP_LEAVE(); return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// if (other.takedamage && other.classname != self.classname) {
	t0 = E(G->other)->takedamage;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SNE(E(G->other)->classname, E(G->self)->classname);
	}
	if (t0 && t1)
	{
		// if ( vlen(self.velocity) > 400 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 400.0f;
		if (QI(t0))
		{
			// ad_ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random();
			ad_ldmg = 10.0f + t0;
			// if (other.flags & ad_FL_CLIENT && self.ad_poisonous) {
			t0 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
			if (t0 && E(G->self)->ad_poisonous)
			{
				// if (other.ad_poisoned) ad_T_Damage (other, self, self, ad_ldmg * 0.25, ad_DAMARMOR);
				if (E(G->other)->ad_poisoned != 0.0f)
				{
					qc::ad_T_Damage(G->other, G->self, G->self, ad_ldmg * 0.25f, G->TRUE_);
					// else ad_PoisonDeBuff(other);
				}
				else
				{
					qc::ad_PoisonDeBuff(G->other);
					// else ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
				}
			}
			else
			{
				qc::ad_T_Damage(G->other, G->self, G->self, ad_ldmg, G->TRUE_);
				// sound (self, ad_CHAN_WEAPON, "blob/hit1.wav", 1, ad_ATTN_NORM);
			}
			qc::sound(G->self, G->TRUE_, QSTR(62045, "blob/hit1.wav"), 1.0f, G->TRUE_);
		}
		// else sound (self, ad_CHAN_WEAPON, "blob/land1.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->TRUE_, QSTR(62046, "blob/land1.wav"), 1.0f, G->TRUE_);
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = ad_SUB_Null;
			QSETI(G->self, fld::touch, 547723, G->ad_SUB_Null);
			// self.think = self.ad_th_run;
			QSETI(G->self, fld::think, 547726, E(G->self)->ad_th_run);
			// self.movetype = ad_MOVETYPE_STEP;
			QSETF(G->self, fld::movetype, 547728, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.nextthink = time + 0.1;
			QSETF(G->self, fld::nextthink, 547731, G->time + 0.100000001f);
		}
		// return; // not on ground yet
		QCPP_LEAVE(); return;
	}
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 547734, G->ad_SUB_Null);
	// if (self.spawnflags & ad_MON_TARBYLESSJUMP) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (random() > ad_skill / 5) self.think =  self.ad_th_run;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) > (G->ad_skill / 5.0f))
		{
			QSETI(G->self, fld::think, 547745, E(G->self)->ad_th_run);
			// else self.think = self.ad_th_jump;
		}
		else
		{
			QSETI(G->self, fld::think, 547749, E(G->self)->ad_th_jump);
			// else self.think = self.ad_th_jump;
		}
	}
	else
	{
		QSETI(G->self, fld::think, 547753, E(G->self)->ad_th_jump);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 547756, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:155
void ad_tbaby_fly1 ()
{
	QCPP_ENTERF(12720, 2);
	// void() ad_tbaby_fly1 =[$fly1, ad_tbaby_fly2] {};
	QCPP_STATE(56.0f, G->ad_tbaby_fly2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:156
void ad_tbaby_fly2 ()
{
	QCPP_ENTERF(12721, 2);
	// void() ad_tbaby_fly2 =[$fly2, ad_tbaby_fly3] {};
	QCPP_STATE(57.0f, G->ad_tbaby_fly3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:157
void ad_tbaby_fly3 ()
{
	QCPP_ENTERF(12722, 2);
	// void() ad_tbaby_fly3 =[$fly3, ad_tbaby_fly4] {};
	QCPP_STATE(58.0f, G->ad_tbaby_fly4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:158
void ad_tbaby_fly4 ()
{
	QCPP_ENTERF(12723, 8);
	// void() ad_tbaby_fly4 =[$fly4, ad_tbaby_fly1] {
	QCPP_STATE(59.0f, G->ad_tbaby_fly1);
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 547768, E(G->self)->cnt + 1.0f);
	// if (self.cnt == 4) self.ad_th_jumpexit();
	if (E(G->self)->cnt == 4.0f)
	{
		QCALLD(E(G->self)->ad_th_jumpexit);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:164
void ad_tbaby_jump1 ()
{
	QCPP_ENTERF(12724, 2);
	// void() ad_tbaby_jump1 =[$jump1, ad_tbaby_jump2] {ad_ai_face();};
	QCPP_STATE(50.0f, G->ad_tbaby_jump2);
	QCPP_CALL(547777, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:165
void ad_tbaby_jump2 ()
{
	QCPP_ENTERF(12725, 2);
	// void() ad_tbaby_jump2 =[$jump2, ad_tbaby_jump3] {ad_ai_face();};
	QCPP_STATE(51.0f, G->ad_tbaby_jump3);
	QCPP_CALL(547780, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:166
void ad_tbaby_jump3 ()
{
	QCPP_ENTERF(12726, 2);
	// void() ad_tbaby_jump3 =[$jump3, ad_tbaby_jump4] {ad_ai_face();};
	QCPP_STATE(52.0f, G->ad_tbaby_jump4);
	QCPP_CALL(547783, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:167
void ad_tbaby_jump4 ()
{
	QCPP_ENTERF(12727, 2);
	// void() ad_tbaby_jump4 =[$jump4, ad_tbaby_jump5] {ad_ai_face();};
	QCPP_STATE(53.0f, G->ad_tbaby_jump5);
	QCPP_CALL(547786, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:168
void ad_tbaby_jump5 ()
{
	QCPP_ENTERF(12728, 7);
	int t0, t1;
	// void() ad_tbaby_jump5 =[$jump5, ad_tbaby_jump6]
	QCPP_STATE(54.0f, G->ad_tbaby_jump6);
	// self.movetype = ad_MOVETYPE_BOUNCE;
	QSETF(G->self, fld::movetype, 547789, G->MOVETYPE_BOUNCE_);
	// self.touch = ad_Tar_JumpTouch;
	QSETI(G->self, fld::touch, 547791, G->ad_Tar_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.origin_z = self.origin_z + 1;
	QSETF(G->self, fld::origin_z, 547797, E(G->self)->origin.z + 1.0f);
	// self.velocity = v_forward * 600 + '0 0 200';
	QSETV3(G->self, fld::velocity, 547801, (G->v_forward * 600.0f) + glm::vec3(0.0f, 0.0f, 200.0f));
	// self.velocity_z = self.velocity_z + random()*150;
	t0 = QI(E(G->self)->velocity.z);
	t1 = QI(qbi::random() * 150.0f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(G->self, fld::velocity_z, 547807, QF(t0));
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	QSETF(G->self, fld::flags, 547813, QF(t0));
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 547815, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:179
void ad_tbaby_jump6 ()
{
	QCPP_ENTERF(12729, 2);
	// void() ad_tbaby_jump6 =[$jump6, ad_tbaby_fly1] {};
	QCPP_STATE(55.0f, G->ad_tbaby_fly1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:185
void ad_tbaby_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(12730, 3);
	// if (self.deadflag > ad_DEAD_NO) { ad_tbaby_finaldeath(); return; }
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		qc::ad_tbaby_finaldeath();
		QCPP_LEAVE(); return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:200
void ad_tbaby_finished ()
{
	QCPP_ENTERF(12731, 3);
	// if (self.healamount > 0) ad_DropHealthpack();
	if (E(G->self)->healamount > 0.0f)
	{
		qc::ad_DropHealthpack();
	}
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:210
void ad_tbaby_explode ()
{
	QCPP_ENTERF(12732, 8);
	glm::vec3 v0, v1;
	// self.deadflag = ad_DEAD_FINISHED;
	QSETF(G->self, fld::deadflag, 547845, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage(G->self, G->self, E(G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	// sound (self, ad_CHAN_BODY, self.ad_death_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	QSETV3(G->self, fld::origin, 547864, v0 - v1);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TAREXPLOSION); // Hard coded explosion
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// if (!ad_ext_dppart) ad_SpawnExplosion(ad_EXPLODE_SMALL, self.origin, ad_SOUND_REXP3);
	if (!QI(G->ad_ext_dppart))
	{
		qc::ad_SpawnExplosion(G->TRUE_, E(G->self)->origin, G->ad_SOUND_REXP3);
		// else sound(self, ad_CHAN_WEAPON, ad_SOUND_REXP3, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->TRUE_, G->ad_SOUND_REXP3, 1.0f, G->TRUE_);
		// ad_tbaby_finished();
	}
	qc::ad_tbaby_finished();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:236
void ad_tbaby_die1 ()
{
	QCPP_ENTERF(12733, 12);
	// self.deadflag = ad_DEAD_EXPLODE;
	QSETF(G->self, fld::deadflag, 547895, G->AID_LAVA_NAILS_);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 547897, 0.0f);
	// self.frame = $exp;
	QSETF(G->self, fld::frame, 547899, 60.0f);
	// self.think = ad_tbaby_explode;
	QSETI(G->self, fld::think, 547901, G->ad_tbaby_explode);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 547904, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:250
void ad_tbaby_finaldeath ()
{
	QCPP_ENTERF(12734, 3);
	// if (self.deadflag == ad_DEAD_DEAD) ad_tbaby_die1();
	if (E(G->self)->deadflag == G->VR_ATT_DAGGER_)
	{
		qc::ad_tbaby_die1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.deadflag == ad_DEAD_EXPLODE) ad_tbaby_explode();
	if (E(G->self)->deadflag == G->AID_LAVA_NAILS_)
	{
		qc::ad_tbaby_explode();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_tbaby_finished();
	qc::ad_tbaby_finished();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:262
void ad_tbaby_die ()
{
	QCPP_ENTERF(12735, 1);
	// ad_monster_death_precheck();
	QCPP_CALL(547919, 0, qct::ad_monster_death_precheck);
	// ad_tbaby_finaldeath();
	QCPP_CALL(547920, 0, qct::ad_tbaby_finaldeath);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_tarbaby.qc:273
void ad_monster_tarbaby ()
{
	QCPP_ENTERF(12736, 1);
	float t0;
	int t1;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_tarbaby.mdl";
	QSETI(G->self, fld::mdl, 547930, QSTR(68851, "progs/mon_tarbaby.mdl"));
	// self.ad_headmdl = ad_string_null;
	QSETI(G->self, fld::ad_headmdl, 547932, G->ad_string_null);
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_idle_sound = "blob/sight1.wav";
	QSETI(G->self, fld::ad_idle_sound, 547936, QSTR(53641, "blob/sight1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_sound = self.ad_idle_sound;
	QSETI(G->self, fld::ad_sight_sound, 547941, E(G->self)->ad_idle_sound);
	// self.ad_pain_sound = self.ad_idle_sound;
	QSETI(G->self, fld::ad_pain_sound, 547944, E(G->self)->ad_idle_sound);
	// self.ad_death_sound = "blob/death1.wav";
	QSETI(G->self, fld::ad_death_sound, 547946, QSTR(62050, "blob/death1.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound ("blob/hit1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62045, "blob/hit1.wav"));
	// precache_sound ("blob/land1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62046, "blob/land1.wav"));
	// if (self.healamount > 0) ad_CacheHealthpacks();
	if (E(G->self)->healamount > 0.0f)
	{
		qc::ad_CacheHealthpacks();
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 547958, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 547960, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 547965, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = ad_HP_MONTARBABY;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 547970, G->VR_TD_FROM_);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	QSETF(G->self, fld::ad_gibhealth, 547972, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 547974, 0.0f);
	// self.ad_pain_flinch = 20;
	QSETF(G->self, fld::ad_pain_flinch, 547976, 20.0f);
	// self.ad_deathstring = " was slimed by a Spawn\n";
	QSETI(G->self, fld::ad_deathstring, 547978, QSTR(56665, " was slimed by a Spawn\n"));
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_TARBABY;
	if (E(G->self)->ad_death_dmg < 1.0f)
	{
		QSETF(G->self, fld::ad_death_dmg, 547983, G->TOOCLOSE_CHARMER_DISTANCE_);
	}
	// if (self.ad_poisonous < 1) self.ad_poisonous = ad_FALSE;
	if (E(G->self)->ad_poisonous < 1.0f)
	{
		QSETF(G->self, fld::ad_poisonous, 547988, 0.0f);
		// else { self.ad_poisonous = ad_TRUE; self.ad_exactskin = 2; }
	}
	else
	{
		QSETF(G->self, fld::ad_poisonous, 547991, G->TRUE_);
		QSETF(G->self, fld::ad_exactskin, 547993, 2.0f);
		// self.ad_resist_shells = self.ad_resist_nails = 0;
	}
	QSETF(G->self, fld::ad_resist_nails, 547995, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 547997, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 547999, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 548001, 0.0f);
	// self.ad_th_checkattack = ad_SpawnCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 548003, G->ad_SpawnCheckAttack);
	// self.ad_th_stand = ad_tbaby_stand1;
	QSETI(G->self, fld::ad_th_stand, 548005, G->ad_tbaby_stand1);
	// self.ad_th_walk = ad_tbaby_walk1;
	QSETI(G->self, fld::ad_th_walk, 548007, G->ad_tbaby_walk1);
	// self.ad_th_run = ad_tbaby_run1;
	QSETI(G->self, fld::ad_th_run, 548009, G->ad_tbaby_run1);
	// self.ad_th_jump = ad_tbaby_jump1;
	QSETI(G->self, fld::ad_th_jump, 548011, G->ad_tbaby_jump1);
	// self.ad_th_jumpexit = ad_tbaby_jump5;
	QSETI(G->self, fld::ad_th_jumpexit, 548013, G->ad_tbaby_jump5);
	// self.ad_th_melee = ad_tbaby_jump1;
	QSETI(G->self, fld::ad_th_melee, 548015, G->ad_tbaby_jump1);
	// self.ad_th_pain = ad_tbaby_pain;
	QSETI(G->self, fld::ad_th_pain, 548017, G->ad_tbaby_pain);
	// self.ad_th_die = ad_tbaby_die;
	QSETI(G->self, fld::ad_th_die, 548019, G->ad_tbaby_die);
	// self.ad_classtype = ad_CT_MONSPAWN;
	QSETF(G->self, fld::ad_classtype, 548021, G->CHARMED_RADIUS_);
	// self.ad_classgroup = ad_CG_SPAWN;
	QSETF(G->self, fld::ad_classgroup, 548023, G->ad_CG_SPAWN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 548025, G->TRUE_);
	// if (self.ad_randomized > 0) {
	if (E(G->self)->ad_randomized > 0.0f)
	{
		// self.nextthink = time + 0.1 + (random()*0.2);
		t0 = G->time + 0.100000001f;
		t1 = QI(qbi::random() * 0.200000003f);
		t0 = t0 + QF(t1);
		QSETF(G->self, fld::nextthink, 548034, t0);
		// self.think = ad_monster_start;
		QSETI(G->self, fld::think, 548036, G->ad_monster_start);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_tbaby_standframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_standframe ();
	QCPP_DONEG();
}
void ad_tbaby_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_stand1 ();
	QCPP_DONEG();
}
void ad_tbaby_hang1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_hang1 ();
	QCPP_DONEG();
}
void ad_tbaby_walkframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_walkframe ();
	QCPP_DONEG();
}
void ad_tbaby_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_walk1 ();
	QCPP_DONEG();
}
void ad_tbaby_runframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_runframe ();
	QCPP_DONEG();
}
void ad_tbaby_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_run1 ();
	QCPP_DONEG();
}
void ad_Tar_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_Tar_JumpTouch ();
	QCPP_DONEG();
}
void ad_tbaby_fly1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_fly1 ();
	QCPP_DONEG();
}
void ad_tbaby_fly2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_fly2 ();
	QCPP_DONEG();
}
void ad_tbaby_fly3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_fly3 ();
	QCPP_DONEG();
}
void ad_tbaby_fly4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_fly4 ();
	QCPP_DONEG();
}
void ad_tbaby_jump1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_jump1 ();
	QCPP_DONEG();
}
void ad_tbaby_jump2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_jump2 ();
	QCPP_DONEG();
}
void ad_tbaby_jump3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_jump3 ();
	QCPP_DONEG();
}
void ad_tbaby_jump4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_jump4 ();
	QCPP_DONEG();
}
void ad_tbaby_jump5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_jump5 ();
	QCPP_DONEG();
}
void ad_tbaby_jump6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_jump6 ();
	QCPP_DONEG();
}
void ad_tbaby_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_tbaby_finished ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_finished ();
	QCPP_DONEG();
}
void ad_tbaby_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_explode ();
	QCPP_DONEG();
}
void ad_tbaby_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_die1 ();
	QCPP_DONEG();
}
void ad_tbaby_finaldeath ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_finaldeath ();
	QCPP_DONEG();
}
void ad_tbaby_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_tbaby_die ();
	QCPP_DONEG();
}
void ad_monster_tarbaby ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_tarbaby ();
	QCPP_DONEG();
}
} // namespace qct
