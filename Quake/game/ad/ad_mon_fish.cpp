// ad_mon_fish.cpp -- the game code of QuakeC's ad/ad_mon_fish.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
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
constexpr int ad_walkframe = 3033;
constexpr int frame = 30;
constexpr int state = 529;
constexpr int think = 44;
constexpr int solid = 9;
constexpr int gravity = 2784;
constexpr int mdl = 496;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int movetype = 8;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_blockudeath = 3820;
constexpr int ad_meleeoffset = 3458;
constexpr int height = 536;
constexpr int ad_randomskin = 3382;
constexpr int ad_deathstring = 3500;
constexpr int ad_liquidblock = 3397;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_move_state = 3402;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_die = 3029;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_melee = 3027;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int pointcontents = 36;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_fish.qc:43
void ad_f_swim ()
{
	QCPP_ENTERF(11679, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 538995, G->time + 0.100000001f);
	// if (self.ad_walkframe == 1) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 1.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// if (self.state == ad_FISH_RUN) self.ad_walkframe = self.ad_walkframe + 2;
	if (E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QSETF(G->self, fld::ad_walkframe, 539006, E(G->self)->ad_walkframe + 2.0f);
		// else self.ad_walkframe = self.ad_walkframe + 1;
	}
	else
	{
		QSETF(G->self, fld::ad_walkframe, 539011, E(G->self)->ad_walkframe + 1.0f);
		// if (self.spawnflags & ad_MON_FISH_SMALL)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $swimS1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 539019, 105.0f + E(G->self)->ad_walkframe);
		// else self.frame = $swim1 + self.ad_walkframe;
	}
	else
	{
		QSETF(G->self, fld::frame, 539024, 39.0f + E(G->self)->ad_walkframe);
		// if (self.ad_walkframe > 17) self.ad_walkframe = 0;
	}
	if (E(G->self)->ad_walkframe > 17.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 539029, 0.0f);
	}
	// if (self.state == ad_FISH_STAND) ad_ai_stand();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_ai_stand();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_FISH_WALK) ad_ai_walk(self.ad_move_state_y);
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		qc::ad_ai_walk(E(G->self)->ad_move_state.y);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_run(self.ad_move_state_z);
	qc::ad_ai_run(E(G->self)->ad_move_state.z);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:66
void ad_f_stand1 ()
{
	QCPP_ENTERF(11680, 2);
	// void() ad_f_stand1 = [ $swim1, ad_f_swim ] { ad_ai_stand();};
	QCPP_STATE(39.0f, G->ad_f_swim);
	QCPP_CALL(539046, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:67
void ad_f_standS1 ()
{
	QCPP_ENTERF(11681, 2);
	// void() ad_f_standS1 = [ $swimS1, ad_f_swim ] { ad_ai_stand(); };
	QCPP_STATE(105.0f, G->ad_f_swim);
	QCPP_CALL(539049, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:69
void ad_f_stand ()
{
	QCPP_ENTERF(11682, 8);
	// self.ad_walkframe = 0; self.state = ad_FISH_STAND;
	QSETF(G->self, fld::ad_walkframe, 539051, 0.0f);
	QSETF(G->self, fld::state, 539053, G->TRUE_);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_standS1();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_standS1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_f_stand1();
	qc::ad_f_stand1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:76
void ad_f_walk1 ()
{
	QCPP_ENTERF(11683, 3);
	// void() ad_f_walk1 = [ $swim1, ad_f_swim ] { ad_ai_walk(self.ad_move_state_y);};
	QCPP_STATE(39.0f, G->ad_f_swim);
	F(OFS_PARM0) = E(G->self)->ad_move_state.y;
	QCPP_CALL(539065, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:77
void ad_f_walkS1 ()
{
	QCPP_ENTERF(11684, 3);
	// void() ad_f_walkS1 = [ $swimS1, ad_f_swim ] { ad_ai_walk(self.ad_move_state_y);};
	QCPP_STATE(105.0f, G->ad_f_swim);
	F(OFS_PARM0) = E(G->self)->ad_move_state.y;
	QCPP_CALL(539069, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:79
void ad_f_walk ()
{
	QCPP_ENTERF(11685, 8);
	// self.ad_walkframe = 0; self.state = ad_FISH_WALK;
	QSETF(G->self, fld::ad_walkframe, 539071, 0.0f);
	QSETF(G->self, fld::state, 539073, G->VR_ATT_DAGGER_);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_walkS1();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_walkS1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_f_walk1();
	qc::ad_f_walk1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:86
void ad_f_run1 ()
{
	QCPP_ENTERF(11686, 3);
	// void() ad_f_run1 = [ $swim1, ad_f_swim ] { ad_ai_run(self.ad_move_state_z);};
	QCPP_STATE(39.0f, G->ad_f_swim);
	F(OFS_PARM0) = E(G->self)->ad_move_state.z;
	QCPP_CALL(539085, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:87
void ad_f_runS1 ()
{
	QCPP_ENTERF(11687, 3);
	// void() ad_f_runS1 = [ $swimS1, ad_f_swim ] { ad_ai_run(self.ad_move_state_z);};
	QCPP_STATE(105.0f, G->ad_f_swim);
	F(OFS_PARM0) = E(G->self)->ad_move_state.z;
	QCPP_CALL(539089, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:89
void ad_f_run ()
{
	QCPP_ENTERF(11688, 8);
	// self.ad_walkframe = 0; self.state = ad_FISH_RUN;
	QSETF(G->self, fld::ad_walkframe, 539091, 0.0f);
	QSETF(G->self, fld::state, 539093, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_runS1();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_runS1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_f_run1();
	qc::ad_f_run1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:97
void ad_fish_melee ()
{
	QCPP_ENTERF(11689, 2);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;    // removed before stroke
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_damagebreakable(5);     // Damage any breakables
	qc::ad_ai_damagebreakable(5.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEFISH,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_Me
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(539114, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// ad_ldmg = (random() + random() + random()) * 2;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 2.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// sound (self, ad_CHAN_VOICE, "fish/bite.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(61966, "fish/bite.wav"), 1.0f, G->TRUE_);
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(QF(E(G->self)->enemy)));
	}
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:118
void ad_f_attack2 ()
{
	QCPP_ENTERF(11690, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 539156, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 539160, E(G->self)->ad_walkframe + 1.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $attackS1 + self.ad_walkframe;
		t1 = QCPP_ADDRESS(G->self, fld::frame, 539168);
		QCPP_STOREP(t1, QI(66.0f + E(G->self)->ad_walkframe));
		// else self.frame = $attack1 + self.ad_walkframe;
	}
	else
	{
		t1 = QCPP_ADDRESS(G->self, fld::frame, 539172);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe));
		// if (self.ad_walkframe > 17) self.think = self.ad_th_run;
	}
	if (E(G->self)->ad_walkframe > 17.0f)
	{
		t1 = QCPP_ADDRESS(G->self, fld::think, 539178);
		QCPP_STOREP(t1, E(G->self)->ad_th_run);
	}
	// if (self.ad_walkframe == 2 || self.ad_walkframe == 8 || self.ad_walkframe == 14)
	t0 = E(G->self)->ad_walkframe == 2.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 8.0f);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 14.0f);
	}
	if (t0 || QF(t1))
	{
		// ad_fish_melee();
		qc::ad_fish_melee();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_charge(self.ad_move_state_y);
	qc::ad_ai_charge(E(G->self)->ad_move_state.y);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:137
void ad_f_attack1 ()
{
	QCPP_ENTERF(11691, 2);
	// void() ad_f_attack1 = [ $attack1, ad_f_attack2 ] {};
	QCPP_STATE(0.0f, G->ad_f_attack2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:138
void ad_f_attackS1 ()
{
	QCPP_ENTERF(11692, 2);
	// void() ad_f_attackS1 = [ $attackS1, ad_f_attack2 ] {};
	QCPP_STATE(66.0f, G->ad_f_attack2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:140
void ad_f_attack ()
{
	QCPP_ENTERF(11693, 4);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 539200, 0.0f);
	// ad_ai_charge(self.ad_move_state_y);
	qc::ad_ai_charge(E(G->self)->ad_move_state.y);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_attackS1();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_attackS1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_f_attack1();
	qc::ad_f_attack1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:148
void ad_f_pain2 ()
{
	QCPP_ENTERF(11694, 11);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 539213, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 539217, E(G->self)->ad_walkframe + 1.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $painS1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 539225, 123.0f + E(G->self)->ad_walkframe);
		// else self.frame = $pain1 + self.ad_walkframe;
	}
	else
	{
		QSETF(G->self, fld::frame, 539230, 57.0f + E(G->self)->ad_walkframe);
		// if (self.ad_walkframe > 8) self.think = self.ad_th_run;
	}
	if (E(G->self)->ad_walkframe > 8.0f)
	{
		QSETI(G->self, fld::think, 539236, E(G->self)->ad_th_run);
	}
	// if (self.ad_walkframe > 1) ad_ai_pain(self.ad_move_state_y/2);
	if (E(G->self)->ad_walkframe > 1.0f)
	{
		qc::ad_ai_pain(E(G->self)->ad_move_state.y / 2.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:161
void ad_f_pain1 ()
{
	QCPP_ENTERF(11695, 2);
	// void() ad_f_pain1 = [ $pain1, ad_f_pain2 ] {};
	QCPP_STATE(57.0f, G->ad_f_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:162
void ad_f_painS1 ()
{
	QCPP_ENTERF(11696, 2);
	// void() ad_f_painS1 = [ $painS1, ad_f_pain2 ] {};
	QCPP_STATE(123.0f, G->ad_f_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:166
void ad_fish_pain (int, int, float)
{
	QCPP_ENTERF(11697, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 539253, 0.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_painS1();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_painS1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_f_pain1();
	qc::ad_f_pain1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:174
void ad_f_deathend ()
{
	QCPP_ENTERF(11698, 1);
	// void() ad_f_deathend = { ad_monster_deadbody_check(); };
	QCPP_CALL(539263, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:177
void ad_f_death2 ()
{
	QCPP_ENTERF(11699, 11);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 539266, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 539270, E(G->self)->ad_walkframe + 1.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $deathS1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 539278, 84.0f + E(G->self)->ad_walkframe);
		// else self.frame = $death1 + self.ad_walkframe;
	}
	else
	{
		QSETF(G->self, fld::frame, 539283, 18.0f + E(G->self)->ad_walkframe);
		// if (self.ad_walkframe < 3) ad_monster_check_gib();
	}
	if (E(G->self)->ad_walkframe < 3.0f)
	{
		qc::ad_monster_check_gib();
	}
	// if (self.ad_walkframe > 2) self.solid = ad_SOLID_NOT;
	if (E(G->self)->ad_walkframe > 2.0f)
	{
		QSETF(G->self, fld::solid, 539292, 0.0f);
	}
	// if (self.ad_walkframe == 19) ad_monster_death_postcheck();
	if (E(G->self)->ad_walkframe == 19.0f)
	{
		qc::ad_monster_death_postcheck();
	}
	// if (self.ad_walkframe > 19) ad_f_deathend();
	if (E(G->self)->ad_walkframe > 19.0f)
	{
		qc::ad_f_deathend();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:193
void ad_f_death1 ()
{
	QCPP_ENTERF(11700, 2);
	// void() ad_f_death1 = [ $death1, ad_f_death2 ] {};
	QCPP_STATE(18.0f, G->ad_f_death2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:194
void ad_f_deathS1 ()
{
	QCPP_ENTERF(11701, 2);
	// void() ad_f_deathS1 = [ $deathS1, ad_f_death2 ] {};
	QCPP_STATE(84.0f, G->ad_f_death2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:198
void ad_fish_die ()
{
	QCPP_ENTERF(11702, 2);
	// if (pointcontents(self.origin) == ad_CONTENT_WATER) self.gravity = 0.25;
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_WATER_)
	{
		QSETF(G->self, fld::gravity, 539311, 0.25f);
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 539316, 0.0f);
		// sound (self, ad_CHAN_VOICE, "fish/death.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(61967, "fish/death.wav"), 1.0f, G->TRUE_);
		// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_deathS1();
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::ad_f_deathS1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_f_death1();
		qc::ad_f_death1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_fish.qc:218
void ad_monster_fish ()
{
	QCPP_ENTERF(11703, 1);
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
	// self.mdl = "progs/mon_fish.mdl"; // Using new model
	QSETI(G->self, fld::mdl, 539340, QSTR(68708, "progs/mon_fish.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_idle_sound = "fish/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 539344, QSTR(61965, "fish/idle.wav"));
	// self.ad_sight_sound = self.ad_idle_sound;
	QSETI(G->self, fld::ad_sight_sound, 539347, E(G->self)->ad_idle_sound);
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("fish/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(61967, "fish/death.wav"));
	// precache_sound ("fish/bite.wav");
	QBUILTIN(qb::precache_sound, QSTR(61966, "fish/bite.wav"));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 539359, G->MOVETYPE_BOUNCE_);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 539361, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 539363, 0.0f);
	// self.ad_gibhealth = -10;
	QSETF(G->self, fld::ad_gibhealth, 539365, -10.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 539367, 0.0f);
	// self.ad_pain_flinch = 1;    // Always in pain
	QSETF(G->self, fld::ad_pain_flinch, 539369, 1.0f);
	// self.ad_steptype = ad_FS_FLYING;   // It has fins!?!
	QSETF(G->self, fld::ad_steptype, 539371, G->MOVETYPE_BOUNCE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 539373, G->TRUE_);
	// self.ad_meleeoffset = '24 0 -8';  // Bite attack offset
	QSETV3(G->self, fld::ad_meleeoffset, 539375, glm::vec3(24.0f, 0.0f, -8.0f));
	// self.height = 0;     // reset enemytarget tracking
	QSETF(G->self, fld::height, 539377, 0.0f);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI(E(G->self)->ad_exactskin))
	{
		QSETF(G->self, fld::ad_randomskin, 539381, 4.0f);
	}
	// self.ad_deathstring = " was fed to the Rotfish\n";
	QSETI(G->self, fld::ad_deathstring, 539383, QSTR(56599, " was fed to the Rotfish\n"));
	// if (self.spawnflags & ad_MON_LIQUIDBLOCK) self.ad_liquidblock = ad_TRUE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_liquidblock, 539389, G->TRUE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 539391, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 539393, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 539395, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 539397, 0.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_FISHS;
		if (E(G->self)->ad_bboxtype < 1.0f)
		{
			QSETF(G->self, fld::ad_bboxtype, 539406, G->FL_MONSTER_);
		}
		// if (self.health < 1) self.health = ad_HP_MONFISH/2;
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 539411, 12.5f);
		}
		// self.ad_move_state = '0 8 12';
		QSETV3(G->self, fld::ad_move_state, 539413, glm::vec3(0.0f, 8.0f, 12.0f));
		// else {
		// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_FISH;
	}
	else
	{
		if (E(G->self)->ad_bboxtype < 1.0f)
		{
			QSETF(G->self, fld::ad_bboxtype, 539419, G->IID_LAVA_NAILGUN_);
		}
		// if (self.health < 1) self.health = ad_HP_MONFISH;
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 539424, G->IID_ROCKETS_);
		}
		// self.ad_move_state = '0 8 12';
		QSETV3(G->self, fld::ad_move_state, 539426, glm::vec3(0.0f, 8.0f, 12.0f));
		// self.ad_th_checkattack = ad_FishCheckAttack;
	}
	QSETI(G->self, fld::ad_th_checkattack, 539428, G->ad_FishCheckAttack);
	// self.ad_th_stand = ad_f_stand;
	QSETI(G->self, fld::ad_th_stand, 539430, G->ad_f_stand);
	// self.ad_th_walk = ad_f_walk;
	QSETI(G->self, fld::ad_th_walk, 539432, G->ad_f_walk);
	// self.ad_th_run = ad_f_run;
	QSETI(G->self, fld::ad_th_run, 539434, G->ad_f_run);
	// self.ad_th_die = ad_fish_die;
	QSETI(G->self, fld::ad_th_die, 539436, G->ad_fish_die);
	// self.ad_th_pain = ad_fish_pain;
	QSETI(G->self, fld::ad_th_pain, 539438, G->ad_fish_pain);
	// self.ad_th_melee = ad_f_attack;
	QSETI(G->self, fld::ad_th_melee, 539440, G->ad_f_attack);
	// self.ad_classtype = ad_CT_MONFISH;
	QSETF(G->self, fld::ad_classtype, 539442, G->ad_CT_MONFISH);
	// self.ad_classgroup = ad_CG_FISH;
	QSETF(G->self, fld::ad_classgroup, 539444, G->ad_CG_FISH);
	// self.ad_classmove = ad_MON_MOVESWIM;
	QSETF(G->self, fld::ad_classmove, 539446, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_f_swim ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_swim ();
	QCPP_DONEG();
}
void ad_f_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_stand1 ();
	QCPP_DONEG();
}
void ad_f_standS1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_standS1 ();
	QCPP_DONEG();
}
void ad_f_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_stand ();
	QCPP_DONEG();
}
void ad_f_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_walk1 ();
	QCPP_DONEG();
}
void ad_f_walkS1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_walkS1 ();
	QCPP_DONEG();
}
void ad_f_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_walk ();
	QCPP_DONEG();
}
void ad_f_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_run1 ();
	QCPP_DONEG();
}
void ad_f_runS1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_runS1 ();
	QCPP_DONEG();
}
void ad_f_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_run ();
	QCPP_DONEG();
}
void ad_fish_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_fish_melee ();
	QCPP_DONEG();
}
void ad_f_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_attack2 ();
	QCPP_DONEG();
}
void ad_f_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_attack1 ();
	QCPP_DONEG();
}
void ad_f_attackS1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_attackS1 ();
	QCPP_DONEG();
}
void ad_f_attack ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_attack ();
	QCPP_DONEG();
}
void ad_f_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_pain2 ();
	QCPP_DONEG();
}
void ad_f_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_pain1 ();
	QCPP_DONEG();
}
void ad_f_painS1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_painS1 ();
	QCPP_DONEG();
}
void ad_fish_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_fish_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_f_deathend ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_deathend ();
	QCPP_DONEG();
}
void ad_f_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_death2 ();
	QCPP_DONEG();
}
void ad_f_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_death1 ();
	QCPP_DONEG();
}
void ad_f_deathS1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_f_deathS1 ();
	QCPP_DONEG();
}
void ad_fish_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_fish_die ();
	QCPP_DONEG();
}
void ad_monster_fish ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_fish ();
	QCPP_DONEG();
}
} // namespace qct
