// ad_mon_fish.cpp -- the game code of QuakeC's ad/ad_mon_fish.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_fish.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int frame = 30;
constexpr int think = 44;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_f_swim = 11679;
constexpr int ad_f_stand1 = 11680;
constexpr int ad_f_standS1 = 11681;
constexpr int ad_f_stand = 11682;
constexpr int ad_f_walk1 = 11683;
constexpr int ad_f_walkS1 = 11684;
constexpr int ad_f_walk = 11685;
constexpr int ad_f_run1 = 11686;
constexpr int ad_f_runS1 = 11687;
constexpr int ad_f_run = 11688;
constexpr int ad_fish_melee = 11689;
constexpr int ad_f_attack2 = 11690;
constexpr int ad_f_attack1 = 11691;
constexpr int ad_f_attackS1 = 11692;
constexpr int ad_f_attack = 11693;
constexpr int ad_f_pain2 = 11694;
constexpr int ad_f_pain1 = 11695;
constexpr int ad_f_painS1 = 11696;
constexpr int ad_fish_pain = 11697;
constexpr int ad_f_deathend = 11698;
constexpr int ad_f_death2 = 11699;
constexpr int ad_f_death1 = 11700;
constexpr int ad_f_deathS1 = 11701;
constexpr int ad_fish_die = 11702;
constexpr int ad_monster_fish = 11703;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm fish_bite_wav {61966}; // "fish/bite.wav"
constexpr game::StrImm fish_death_wav {61967}; // "fish/death.wav"
constexpr game::StrImm fish_idle_wav {61965}; // "fish/idle.wav"
constexpr game::StrImm progs_mon_fish_mdl {68708}; // "progs/mon_fish.mdl"
constexpr game::StrImm was_fed_to_the_rotfish_nl {56599}; // " was fed to the Rotfish\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_fish.qc:43
void ad_f_swim ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_swim);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_walkframe == 1) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 1.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// if (self.state == ad_FISH_RUN) self.ad_walkframe = self.ad_walkframe + 2;
	if (E (G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		// else self.ad_walkframe = self.ad_walkframe + 1;
	}
	else
	{
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		// if (self.spawnflags & ad_MON_FISH_SMALL)
	}
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $swimS1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 105.0f + E (G->self)->ad_walkframe);
		// else self.frame = $swim1 + self.ad_walkframe;
	}
	else
	{
		game::self ().set (&qfields::frame, 39.0f + E (G->self)->ad_walkframe);
		// if (self.ad_walkframe > 17) self.ad_walkframe = 0;
	}
	if (E (G->self)->ad_walkframe > 17.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// if (self.state == ad_FISH_STAND) ad_ai_stand();
	if (E (G->self)->state == G->TRUE_)
	{
		qc::ad_ai_stand ();
		// };
		return;
	}
	// else if (self.state == ad_FISH_WALK) ad_ai_walk(self.ad_move_state_y);
	if (E (G->self)->state == G->VR_ATT_DAGGER_)
	{
		qc::ad_ai_walk (E (G->self)->ad_move_state.y);
		// };
		return;
	}
	// else ad_ai_run(self.ad_move_state_z);
	qc::ad_ai_run (E (G->self)->ad_move_state.z);
	// };
}

// ad/ad_mon_fish.qc:66
void ad_f_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_stand1);
	// void() ad_f_stand1 = [ $swim1, ad_f_swim ] { ad_ai_stand();};
	game::self ().state (39.0f, G->ad_f_swim);
	qc::ad_ai_stand ();
}

// ad/ad_mon_fish.qc:67
void ad_f_standS1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_standS1);
	// void() ad_f_standS1 = [ $swimS1, ad_f_swim ] { ad_ai_stand(); };
	game::self ().state (105.0f, G->ad_f_swim);
	qc::ad_ai_stand ();
}

// ad/ad_mon_fish.qc:69
void ad_f_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_stand);
	// self.ad_walkframe = 0; self.state = ad_FISH_STAND;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, G->TRUE_);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_standS1();
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_standS1 ();
		// };
		return;
	}
	// else ad_f_stand1();
	qc::ad_f_stand1 ();
	// };
}

// ad/ad_mon_fish.qc:76
void ad_f_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_walk1);
	// void() ad_f_walk1 = [ $swim1, ad_f_swim ] { ad_ai_walk(self.ad_move_state_y);};
	game::self ().state (39.0f, G->ad_f_swim);
	qc::ad_ai_walk (E (G->self)->ad_move_state.y);
}

// ad/ad_mon_fish.qc:77
void ad_f_walkS1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_walkS1);
	// void() ad_f_walkS1 = [ $swimS1, ad_f_swim ] { ad_ai_walk(self.ad_move_state_y);};
	game::self ().state (105.0f, G->ad_f_swim);
	qc::ad_ai_walk (E (G->self)->ad_move_state.y);
}

// ad/ad_mon_fish.qc:79
void ad_f_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_walk);
	// self.ad_walkframe = 0; self.state = ad_FISH_WALK;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_walkS1();
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_walkS1 ();
		// };
		return;
	}
	// else ad_f_walk1();
	qc::ad_f_walk1 ();
	// };
}

// ad/ad_mon_fish.qc:86
void ad_f_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_run1);
	// void() ad_f_run1 = [ $swim1, ad_f_swim ] { ad_ai_run(self.ad_move_state_z);};
	game::self ().state (39.0f, G->ad_f_swim);
	qc::ad_ai_run (E (G->self)->ad_move_state.z);
}

// ad/ad_mon_fish.qc:87
void ad_f_runS1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_runS1);
	// void() ad_f_runS1 = [ $swimS1, ad_f_swim ] { ad_ai_run(self.ad_move_state_z);};
	game::self ().state (105.0f, G->ad_f_swim);
	qc::ad_ai_run (E (G->self)->ad_move_state.z);
}

// ad/ad_mon_fish.qc:89
void ad_f_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_run);
	// self.ad_walkframe = 0; self.state = ad_FISH_RUN;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_runS1();
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_runS1 ();
		// };
		return;
	}
	// else ad_f_run1();
	qc::ad_f_run1 ();
	// };
}

// ad/ad_mon_fish.qc:97
void ad_fish_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fish_melee);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;    // removed before stroke
	if (!E (G->self)->enemy)
	{
		return;
	}
	// ad_ai_damagebreakable(5);     // Damage any breakables
	qc::ad_ai_damagebreakable (5.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEFISH,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_Me
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (539114, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// ad_ldmg = (random() + random() + random()) * 2;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 2.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// sound (self, ad_CHAN_VOICE, "fish/bite.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::fish_bite_wav, 1.0f, G->TRUE_);
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_fish.qc:118
void ad_f_attack2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_attack2);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL)
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $attackS1 + self.ad_walkframe;
		t1 = QCPP_ADDRESS (G->self, fld::frame, 539168);
		QCPP_STOREP (t1, QI (66.0f + E (G->self)->ad_walkframe));
		// else self.frame = $attack1 + self.ad_walkframe;
	}
	else
	{
		t1 = QCPP_ADDRESS (G->self, fld::frame, 539172);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe));
		// if (self.ad_walkframe > 17) self.think = self.ad_th_run;
	}
	if (E (G->self)->ad_walkframe > 17.0f)
	{
		t1 = QCPP_ADDRESS (G->self, fld::think, 539178);
		QCPP_STOREP (t1, E (G->self)->ad_th_run);
	}
	// if (self.ad_walkframe == 2 || self.ad_walkframe == 8 || self.ad_walkframe == 14)
	t0 = E (G->self)->ad_walkframe == 2.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 8.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 14.0f);
	}
	if (t0 || QF (t1))
	{
		// ad_fish_melee();
		qc::ad_fish_melee ();
		// };
		return;
	}
	// else ad_ai_charge(self.ad_move_state_y);
	qc::ad_ai_charge (game::self (), E (G->self)->ad_move_state.y);
	// };
}

// ad/ad_mon_fish.qc:137
void ad_f_attack1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_attack1);
	// void() ad_f_attack1 = [ $attack1, ad_f_attack2 ] {};
	game::self ().state (0.0f, G->ad_f_attack2);
}

// ad/ad_mon_fish.qc:138
void ad_f_attackS1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_attackS1);
	// void() ad_f_attackS1 = [ $attackS1, ad_f_attack2 ] {};
	game::self ().state (66.0f, G->ad_f_attack2);
}

// ad/ad_mon_fish.qc:140
void ad_f_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_attack);
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// ad_ai_charge(self.ad_move_state_y);
	qc::ad_ai_charge (self, self->ad_move_state.y);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_attackS1();
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_attackS1 ();
		// };
		return;
	}
	// else ad_f_attack1();
	qc::ad_f_attack1 ();
	// };
}

// ad/ad_mon_fish.qc:148
void ad_f_pain2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_pain2);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $painS1 + self.ad_walkframe;
		self.set (&qfields::frame, 123.0f + self->ad_walkframe);
		// else self.frame = $pain1 + self.ad_walkframe;
	}
	else
	{
		self.set (&qfields::frame, 57.0f + self->ad_walkframe);
		// if (self.ad_walkframe > 8) self.think = self.ad_th_run;
	}
	if (self->ad_walkframe > 8.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
	}
	// if (self.ad_walkframe > 1) ad_ai_pain(self.ad_move_state_y/2);
	if (self->ad_walkframe > 1.0f)
	{
		qc::ad_ai_pain (self, self->ad_move_state.y / 2.0f);
	}
	// };
}

// ad/ad_mon_fish.qc:161
void ad_f_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_pain1);
	// void() ad_f_pain1 = [ $pain1, ad_f_pain2 ] {};
	game::self ().state (57.0f, G->ad_f_pain2);
}

// ad/ad_mon_fish.qc:162
void ad_f_painS1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_painS1);
	// void() ad_f_painS1 = [ $painS1, ad_f_pain2 ] {};
	game::self ().state (123.0f, G->ad_f_pain2);
}

// ad/ad_mon_fish.qc:166
void ad_fish_pain (Ent self, Ent, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fish_pain);
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_painS1();
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_f_painS1 ();
		// };
		return;
	}
	// else ad_f_pain1();
	qc::ad_f_pain1 ();
	// };
}

// ad/ad_mon_fish.qc:174
void ad_f_deathend (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_deathend);
	// void() ad_f_deathend = { ad_monster_deadbody_check(); };
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_fish.qc:177
void ad_f_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_death2);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL)
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $deathS1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 84.0f + E (G->self)->ad_walkframe);
		// else self.frame = $death1 + self.ad_walkframe;
	}
	else
	{
		game::self ().set (&qfields::frame, 18.0f + E (G->self)->ad_walkframe);
		// if (self.ad_walkframe < 3) ad_monster_check_gib();
	}
	if (E (G->self)->ad_walkframe < 3.0f)
	{
		qc::ad_monster_check_gib ();
	}
	// if (self.ad_walkframe > 2) self.solid = ad_SOLID_NOT;
	if (E (G->self)->ad_walkframe > 2.0f)
	{
		game::self ().set (&qfields::solid, 0.0f);
	}
	// if (self.ad_walkframe == 19) ad_monster_death_postcheck();
	if (E (G->self)->ad_walkframe == 19.0f)
	{
		qc::ad_monster_death_postcheck (game::self ());
	}
	// if (self.ad_walkframe > 19) ad_f_deathend();
	if (E (G->self)->ad_walkframe > 19.0f)
	{
		qc::ad_f_deathend (game::self ());
	}
	// };
}

// ad/ad_mon_fish.qc:193
void ad_f_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_death1);
	// void() ad_f_death1 = [ $death1, ad_f_death2 ] {};
	game::self ().state (18.0f, G->ad_f_death2);
}

// ad/ad_mon_fish.qc:194
void ad_f_deathS1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_f_deathS1);
	// void() ad_f_deathS1 = [ $deathS1, ad_f_death2 ] {};
	game::self ().state (84.0f, G->ad_f_death2);
}

// ad/ad_mon_fish.qc:198
void ad_fish_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fish_die);
	// if (pointcontents(self.origin) == ad_CONTENT_WATER) self.gravity = 0.25;
	if (bi::pointcontents (E (G->self)->origin) == G->CONTENT_WATER_)
	{
		game::self ().set (&qfields::gravity, 0.25f);
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// self.ad_walkframe = 0;
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		// sound (self, ad_CHAN_VOICE, "fish/death.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::fish_death_wav, 1.0f, G->TRUE_);
		// if (self.spawnflags & ad_MON_FISH_SMALL) ad_f_deathS1();
		if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::ad_f_deathS1 ();
			// };
			return;
		}
		// else ad_f_death1();
		qc::ad_f_death1 ();
	}
	// };
}

// ad/ad_mon_fish.qc:218
void ad_monster_fish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_fish);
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
	// self.mdl = "progs/mon_fish.mdl"; // Using new model
	game::self ().set (&qfields::mdl, qstr::progs_mon_fish_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.ad_idle_sound = "fish/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::fish_idle_wav);
	// self.ad_sight_sound = self.ad_idle_sound;
	game::self ().set (&qfields::ad_sight_sound, E (G->self)->ad_idle_sound);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound ("fish/death.wav");
	bi::precache_sound (qstr::fish_death_wav);
	// precache_sound ("fish/bite.wav");
	bi::precache_sound (qstr::fish_bite_wav);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// self.ad_gibhealth = -10;
	game::self ().set (&qfields::ad_gibhealth, -10.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 1;    // Always in pain
	game::self ().set (&qfields::ad_pain_flinch, 1.0f);
	// self.ad_steptype = ad_FS_FLYING;   // It has fins!?!
	game::self ().set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '24 0 -8';  // Bite attack offset
	game::self ().set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, -8.0f));
	// self.height = 0;     // reset enemytarget tracking
	game::self ().set (&qfields::height, 0.0f);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI (E (G->self)->ad_exactskin))
	{
		game::self ().set (&qfields::ad_randomskin, 4.0f);
	}
	// self.ad_deathstring = " was fed to the Rotfish\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_fed_to_the_rotfish_nl);
	// if (self.spawnflags & ad_MON_LIQUIDBLOCK) self.ad_liquidblock = ad_TRUE;
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		game::self ().set (&qfields::ad_liquidblock, G->TRUE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.spawnflags & ad_MON_FISH_SMALL) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_FISHS;
		if (E (G->self)->ad_bboxtype < 1.0f)
		{
			game::self ().set (&qfields::ad_bboxtype, G->FL_MONSTER_);
		}
		// if (self.health < 1) self.health = ad_HP_MONFISH/2;
		if (E (G->self)->health < 1.0f)
		{
			game::self ().set (&qfields::health, 12.5f);
		}
		// self.ad_move_state = '0 8 12';
		game::self ().set (&qfields::ad_move_state, glm::vec3 (0.0f, 8.0f, 12.0f));
		// else {
		// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_FISH;
	}
	else
	{
		if (E (G->self)->ad_bboxtype < 1.0f)
		{
			game::self ().set (&qfields::ad_bboxtype, G->IID_LAVA_NAILGUN_);
		}
		// if (self.health < 1) self.health = ad_HP_MONFISH;
		if (E (G->self)->health < 1.0f)
		{
			game::self ().set (&qfields::health, G->IID_ROCKETS_);
		}
		// self.ad_move_state = '0 8 12';
		game::self ().set (&qfields::ad_move_state, glm::vec3 (0.0f, 8.0f, 12.0f));
		// self.ad_th_checkattack = ad_FishCheckAttack;
	}
	game::self ().set (&qfields::ad_th_checkattack, G->ad_FishCheckAttack);
	// self.ad_th_stand = ad_f_stand;
	game::self ().set (&qfields::ad_th_stand, G->ad_f_stand);
	// self.ad_th_walk = ad_f_walk;
	game::self ().set (&qfields::ad_th_walk, G->ad_f_walk);
	// self.ad_th_run = ad_f_run;
	game::self ().set (&qfields::ad_th_run, G->ad_f_run);
	// self.ad_th_die = ad_fish_die;
	game::self ().set (&qfields::ad_th_die, G->ad_fish_die);
	// self.ad_th_pain = ad_fish_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_fish_pain);
	// self.ad_th_melee = ad_f_attack;
	game::self ().set (&qfields::ad_th_melee, G->ad_f_attack);
	// self.ad_classtype = ad_CT_MONFISH;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONFISH);
	// self.ad_classgroup = ad_CG_FISH;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_FISH);
	// self.ad_classmove = ad_MON_MOVESWIM;
	game::self ().set (&qfields::ad_classmove, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_f_swim ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_swim ();
	QCPP_DONEG ();
}
void ad_f_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_stand1 ();
	QCPP_DONEG ();
}
void ad_f_standS1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_standS1 ();
	QCPP_DONEG ();
}
void ad_f_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_stand ();
	QCPP_DONEG ();
}
void ad_f_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_walk1 ();
	QCPP_DONEG ();
}
void ad_f_walkS1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_walkS1 ();
	QCPP_DONEG ();
}
void ad_f_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_walk ();
	QCPP_DONEG ();
}
void ad_f_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_run1 ();
	QCPP_DONEG ();
}
void ad_f_runS1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_runS1 ();
	QCPP_DONEG ();
}
void ad_f_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_run ();
	QCPP_DONEG ();
}
void ad_fish_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_fish_melee ();
	QCPP_DONEG ();
}
void ad_f_attack2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_attack2 ();
	QCPP_DONEG ();
}
void ad_f_attack1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_attack1 ();
	QCPP_DONEG ();
}
void ad_f_attackS1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_attackS1 ();
	QCPP_DONEG ();
}
void ad_f_attack ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_attack (game::self ());
	QCPP_DONEG ();
}
void ad_f_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_pain2 (game::self ());
	QCPP_DONEG ();
}
void ad_f_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_pain1 ();
	QCPP_DONEG ();
}
void ad_f_painS1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_painS1 ();
	QCPP_DONEG ();
}
void ad_fish_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_fish_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_f_deathend ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_deathend (game::self ());
	QCPP_DONEG ();
}
void ad_f_death2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_death2 ();
	QCPP_DONEG ();
}
void ad_f_death1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_death1 ();
	QCPP_DONEG ();
}
void ad_f_deathS1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_f_deathS1 ();
	QCPP_DONEG ();
}
void ad_fish_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_fish_die ();
	QCPP_DONEG ();
}
void ad_monster_fish ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_fish ();
	QCPP_DONEG ();
}
} // namespace qct
