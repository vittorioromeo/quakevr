// orig_mon_knight.cpp -- the game code of QuakeC's orig_mon_knight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/orig_mon_knight.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/orig_mon_knight.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int knight_stand1 = 5502;
constexpr int knight_stand2 = 5503;
constexpr int knight_stand3 = 5504;
constexpr int knight_stand4 = 5505;
constexpr int knight_stand5 = 5506;
constexpr int knight_stand6 = 5507;
constexpr int knight_stand7 = 5508;
constexpr int knight_stand8 = 5509;
constexpr int knight_stand9 = 5510;
constexpr int kn_idle_sound = 5511;
constexpr int knight_walk1 = 5512;
constexpr int knight_walk2 = 5513;
constexpr int knight_walk3 = 5514;
constexpr int knight_walk4 = 5515;
constexpr int knight_walk5 = 5516;
constexpr int knight_walk6 = 5517;
constexpr int knight_walk7 = 5518;
constexpr int knight_walk8 = 5519;
constexpr int knight_walk9 = 5520;
constexpr int knight_walk10 = 5521;
constexpr int knight_walk11 = 5522;
constexpr int knight_walk12 = 5523;
constexpr int knight_walk13 = 5524;
constexpr int knight_walk14 = 5525;
constexpr int knight_run1 = 5526;
constexpr int knight_run2 = 5527;
constexpr int knight_run3 = 5528;
constexpr int knight_run4 = 5529;
constexpr int knight_run5 = 5530;
constexpr int knight_run6 = 5531;
constexpr int knight_run7 = 5532;
constexpr int knight_run8 = 5533;
constexpr int knight_runatk1 = 5534;
constexpr int knight_runatk2 = 5535;
constexpr int knight_runatk3 = 5536;
constexpr int knight_runatk4 = 5537;
constexpr int knight_runatk5 = 5538;
constexpr int knight_runatk6 = 5539;
constexpr int knight_runatk7 = 5540;
constexpr int knight_runatk8 = 5541;
constexpr int knight_runatk9 = 5542;
constexpr int knight_runatk10 = 5543;
constexpr int knight_runatk11 = 5544;
constexpr int knight_atk1 = 5545;
constexpr int knight_atk2 = 5546;
constexpr int knight_atk3 = 5547;
constexpr int knight_atk4 = 5548;
constexpr int knight_atk5 = 5549;
constexpr int knight_atk6 = 5550;
constexpr int knight_atk7 = 5551;
constexpr int knight_atk8 = 5552;
constexpr int knight_atk9 = 5553;
constexpr int knight_atk10 = 5554;
constexpr int knight_pain1 = 5555;
constexpr int knight_pain2 = 5556;
constexpr int knight_pain3 = 5557;
constexpr int knight_painb1 = 5558;
constexpr int knight_painb2 = 5559;
constexpr int knight_painb3 = 5560;
constexpr int knight_painb4 = 5561;
constexpr int knight_painb5 = 5562;
constexpr int knight_painb6 = 5563;
constexpr int knight_painb7 = 5564;
constexpr int knight_painb8 = 5565;
constexpr int knight_painb9 = 5566;
constexpr int knight_painb10 = 5567;
constexpr int knight_painb11 = 5568;
constexpr int knight_pain = 5569;
constexpr int knight_bow1 = 5570;
constexpr int knight_bow2 = 5571;
constexpr int knight_bow3 = 5572;
constexpr int knight_bow4 = 5573;
constexpr int knight_bow5 = 5574;
constexpr int knight_bow6 = 5575;
constexpr int knight_bow7 = 5576;
constexpr int knight_bow8 = 5577;
constexpr int knight_bow9 = 5578;
constexpr int knight_bow10 = 5579;
constexpr int knight_die1 = 5580;
constexpr int knight_die2 = 5581;
constexpr int knight_die3 = 5582;
constexpr int knight_die4 = 5583;
constexpr int knight_die5 = 5584;
constexpr int knight_die6 = 5585;
constexpr int knight_die7 = 5586;
constexpr int knight_die8 = 5587;
constexpr int knight_die9 = 5588;
constexpr int knight_die10 = 5589;
constexpr int knight_dieb1 = 5590;
constexpr int knight_dieb2 = 5591;
constexpr int knight_dieb3 = 5592;
constexpr int knight_dieb4 = 5593;
constexpr int knight_dieb5 = 5594;
constexpr int knight_dieb6 = 5595;
constexpr int knight_dieb7 = 5596;
constexpr int knight_dieb8 = 5597;
constexpr int knight_dieb9 = 5598;
constexpr int knight_dieb10 = 5599;
constexpr int knight_dieb11 = 5600;
constexpr int knight_die = 5601;
constexpr int knight_pause = 5602;
constexpr int knight_pause1 = 5603;
constexpr int monster_knight = 5604;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_knight_mdl {55473}; // "progs/knight.mdl"
constexpr game::StrImm progs_statgib1_mdl {53452}; // "progs/statgib1.mdl"
constexpr game::StrImm progs_statgib2_mdl {53453}; // "progs/statgib2.mdl"
constexpr game::StrImm progs_statgib3_mdl {53454}; // "progs/statgib3.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm statue_death_wav {61969}; // "statue/death.wav"
constexpr game::StrImm statue_idle_wav {61984}; // "statue/idle.wav"
constexpr game::StrImm statue_not_targeted_nl {61989}; // "statue not targeted\n"
constexpr game::StrImm statue_pain_wav {61968}; // "statue/pain.wav"
constexpr game::StrImm statue_see_wav {61985}; // "statue/see.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// orig_mon_knight.qc:61
void kn_idle_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::kn_idle_sound);
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
		{
			// sound(self, CHAN_VOICE, VR_StatueFile("statue/idle.wav", "knight/idle.wav"), 1, ATTN_IDLE);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_idle_wav, qstr::knight_idle_wav).id ();
			qc::sound (self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_IDLE);
			// };
			return;
		}
		// sound(self, CHAN_VOICE, "knight/idle.wav", 1, ATTN_IDLE);
		qc::sound (self, qk::CHAN_VOICE, qstr::knight_idle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// };
}

// orig_mon_knight.qc:99
static void knight_runatk1_act (Ent self)
{
	QCPP_VM ();
	// void()    knight_runatk1    =[    $runattack1,        knight_runatk2    ]
	bool t0;
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword2.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (self, qk::CHAN_WEAPON, qstr::knight_sword2_wav, 1.0f, qk::ATTN_NORM);
		// else
		// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::VR_SoundVaried (self, qk::CHAN_WEAPON, qstr::knight_sword1_wav, 1.0f, qk::ATTN_NORM);
		// ai_charge(20);
	}
	qc::ai_charge (self, 20.0f);
	// };
}

// orig_mon_knight.qc:118
static void knight_atk1_act (Ent self)
{
	QCPP_VM ();
	// void()    knight_atk1    =[    $attackb1,        knight_atk2    ]
	// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (self, qk::CHAN_WEAPON, qstr::knight_sword1_wav, 1.0f, qk::ATTN_NORM);
	// ai_charge(0);};
	qc::ai_charge (self, 0.0f);
}

// orig_mon_knight.qc:156
void knight_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_pain);
	float r;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// r = random();
	r = qbi::random ();
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/pain.wav", "knight/khurt.wav"), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_pain_wav, qstr::knight_khurt_wav).id ();
		qc::sound (self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
		// else
		// sound(self, CHAN_VOICE, "knight/khurt.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::knight_khurt_wav, 1.0f, qk::ATTN_NORM);
		// if(r < 0.85)
	}
	if (r < 0.850000024f)
	{
		// knight_pain1();
		game::playFrame (G->knight_pain1);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// };
		return;
	}
	// knight_painb1();
	game::playFrame (G->knight_painb1, self);
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// };
}

// orig_mon_knight.qc:227
void knight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die);
	const Ent self = game::self ();
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t2 = F (86275); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_AG_Dying() && !(!VR_OtherFlags() && (self.spawnflags & 2)))
	t0 = !qc::VR_AG_Dying ();
	if (QI (t0))
	{
		t1 = !qc::VR_OtherFlags ();
		if (QI (t1))
		{
			t2 = (float)((int)self->spawnflags & (int)2.0f);
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// VR_DropKnightSword(FALSE);
		qc::VR_DropKnightSword (self, 0.0f);
	}
	// if(self.health < -40)
	if (self->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		// ThrowHead ("progs/h_knight.mdl", self.health);
		// (adhead: an armed AD knight's own head, the Death Guard's, the Crossbow Knight's: VR_AM_HeadOf)
		qc::ThrowHead (self, qc::VR_AM_HeadOf (self, qstr::progs_h_knight_mdl), self->health);
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
		{
			// ThrowGib(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"), self.health);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::progs_statgib1_mdl, qstr::progs_vr_rock1_mdl).id ();
			qc::ThrowGib (self, Str (QI (F (OFS_RETURN))), self->health);
			// ThrowGib(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"), self.health);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::progs_statgib2_mdl, qstr::progs_vr_rock2_mdl).id ();
			qc::ThrowGib (self, Str (QI (F (OFS_RETURN))), self->health);
			// ThrowGib(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"), self.health);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::progs_statgib3_mdl, qstr::progs_vr_rock3_mdl).id ();
			qc::ThrowGib (self, Str (QI (F (OFS_RETURN))), self->health);
			// return;
			return;
		}
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// return;
		return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/death.wav", "knight/kdeath.wav"), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_death_wav, qstr::knight_kdeath_wav).id ();
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
		// else
		// sound(self, CHAN_VOICE, "knight/kdeath.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::knight_kdeath_wav, 1.0f, qk::ATTN_NORM);
		// if(random() < 0.5)
	}
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// knight_die1();
		game::playFrame (G->knight_die1);
		// };
		return;
	}
	// knight_dieb1();
	game::playFrame (G->knight_dieb1);
	// };
}

// orig_mon_knight.qc:269
void knight_pause (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_pause);
	// sound(self, CHAN_VOICE, VR_StatueFile("statue/see.wav", "knight/ksight.wav"), 1, ATTN_NORM);
	I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_see_wav, qstr::knight_ksight_wav).id ();
	qc::sound (self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// self.th_stand = knight_stand1;
	self.set (&qfields::th_stand, G->knight_stand1);
	// self.th_walk = knight_walk1;
	self.set (&qfields::th_walk, G->knight_walk1);
	// self.th_run = knight_run1;
	self.set (&qfields::th_run, G->knight_run1);
	// self.th_melee = knight_atk1;
	self.set (&qfields::th_melee, G->knight_atk1);
	// self.th_pain = knight_pain;
	self.set (&qfields::th_pain, G->knight_pain);
	// self.th_die = knight_die;
	self.set (&qfields::th_die, G->knight_die);
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// self.think = knight_run1;
	self.set (&qfields::think, G->knight_run1);
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = FoundTarget;
	self.set (&qfields::think, G->FoundTarget);
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// };
}

// orig_mon_knight.qc:291
void knight_pause1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_pause1);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.use = knight_pause;
	self.set (&qfields::use, G->knight_pause);
	// self.think = knight_pause1;
	self.set (&qfields::think, G->knight_pause1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED monster_knight (1 0 0) (-16 -16 -24) (16 16 40) Ambush Statue

Statue - select this to use the stone skin and have him frozen in place.

delay: time from sight to attack (default 5)
frame: frame to be frozen in. (default 44)
*/
// orig_mon_knight.qc:306
void monster_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_knight);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_AKN_Replace()) return; // VR: its armed version, a sword in its hand (vr_agknight: vr_armedrepl.qc)
	t0 = qc::VR_AKN_Replace () != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_knight, $painb9, knight_painb9); // VR: knocked down (vr_knockdown.qc): low: painb9 on rises
	qc::VR_Knockdown_SetupOwn (game::self (), G->cvarh_vr_knockdown_chance_knight, 39.0f, G->knight_painb9);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model("progs/knight.mdl");
	bi::precache_model (qstr::progs_knight_mdl);
	// precache_model("progs/h_knight.mdl");
	bi::precache_model (qstr::progs_h_knight_mdl);
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)2.0f);
	}
	if (t0 && t1)
	{
		// precache_model(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"));
		bi::precache_model (Str (QI (qc::VR_StatueFile (qstr::progs_statgib1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
		// precache_model(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"));
		bi::precache_model (Str (QI (qc::VR_StatueFile (qstr::progs_statgib2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
		// precache_model(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"));
		bi::precache_model (Str (QI (qc::VR_StatueFile (qstr::progs_statgib3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
		// precache_sound(VR_StatueFile("statue/see.wav", "knight/ksight.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_see_wav, qstr::knight_ksight_wav).bits ())));
		// precache_sound(VR_StatueFile("statue/idle.wav", "knight/idle.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_idle_wav, qstr::knight_idle_wav).bits ())));
		// precache_sound(VR_StatueFile("statue/pain.wav", "knight/khurt.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_pain_wav, qstr::knight_khurt_wav).bits ())));
		// precache_sound(VR_StatueFile("statue/death.wav", "knight/kdeath.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_death_wav, qstr::knight_kdeath_wav).bits ())));
		// else
		// precache_sound("knight/kdeath.wav");
	}
	else
	{
		bi::precache_sound (qstr::knight_kdeath_wav);
		// precache_sound("knight/khurt.wav");
		bi::precache_sound (qstr::knight_khurt_wav);
		// precache_sound("knight/ksight.wav");
		bi::precache_sound (qstr::knight_ksight_wav);
		// precache_sound("knight/idle.wav");
		bi::precache_sound (qstr::knight_idle_wav);
		// precache_sound("knight/sword1.wav");
	}
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	}
	if ((t0 && t1) && !E (G->self)->cnt)
	{
		// self.cnt = -1;
		game::self ().set (&qfields::cnt, -1.0f);
	}
	// self.health = 75;
	game::self ().set (&qfields::health, 75.0f);
	// monster_add_to_counter();
	qc::monster_add_to_counter (game::self ());
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		// self.use = knight_start;
		game::self ().set (&qfields::use, G->knight_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, "progs/knight.mdl");
	bi::setmodel (G->self, qstr::progs_knight_mdl);
	// setsize(self, '-12 -12 -24', '12 12 26');
	bi::setsize (G->self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 26.0f));
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)2.0f))
	{
		// if(self.frame == 0)
		if (E (G->self)->frame == 0.0f)
		{
			// self.frame = 44;
			game::self ().set (&qfields::frame, 44.0f);
		}
		// self.skin = 1;
		game::self ().set (&qfields::skin, 1.0f);
		// if(!self.targetname)
		if (QCPP_SNOT (E (G->self)->targetname))
		{
			// dprint("statue not targeted\n");
			bi::dprint (qstr::statue_not_targeted_nl);
			// dprint(self.classname);
			bi::dprint (E (G->self)->classname);
			// dprint(" at ");
			bi::dprint (qstr::at);
			// dprint(vtos(self.origin));
			bi::dprint (bi::vtos (E (G->self)->origin));
			// dprint("\n");
			bi::dprint (qstr::nl);
			// return;
			return;
		}
		// self.use = knight_pause;
		game::self ().set (&qfields::use, G->knight_pause);
		// self.th_stand = knight_pause1;
		game::self ().set (&qfields::th_stand, G->knight_pause1);
		// self.th_walk = knight_pause1;
		game::self ().set (&qfields::th_walk, G->knight_pause1);
		// self.th_run = knight_pause1;
		game::self ().set (&qfields::th_run, G->knight_pause1);
		// walkmonster_start();
		qc::walkmonster_start (game::self ());
		// };
		return;
	}
	// self.th_stand = knight_stand1;
	game::self ().set (&qfields::th_stand, G->knight_stand1);
	// self.th_walk = knight_walk1;
	game::self ().set (&qfields::th_walk, G->knight_walk1);
	// self.th_run = knight_run1;
	game::self ().set (&qfields::th_run, G->knight_run1);
	// self.th_melee = knight_atk1;
	game::self ().set (&qfields::th_melee, G->knight_atk1);
	// self.th_pain = knight_pain;
	game::self ().set (&qfields::th_pain, G->knight_pain);
	// self.th_die = knight_die;
	game::self ().set (&qfields::th_die, G->knight_die);
	// walkmonster_start();
	qc::walkmonster_start (game::self ());
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_knight[] = {
	// orig_mon_knight.qc:50
	{fnum::knight_stand1, 0, fnum::knight_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::knight_stand2, 1, fnum::knight_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::knight_stand3, 2, fnum::knight_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::knight_stand4, 3, fnum::knight_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::knight_stand5, 4, fnum::knight_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::knight_stand6, 5, fnum::knight_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::knight_stand7, 6, fnum::knight_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::knight_stand8, 7, fnum::knight_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::knight_stand9, 8, fnum::knight_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand9

	// orig_mon_knight.qc:71
	{fnum::knight_walk1, 52, fnum::knight_walk2, [] (Ent self) { qc::kn_idle_sound (self); qc::ai_walk (3.0f); }}, // $walk1
	{fnum::knight_walk2, 53, fnum::knight_walk3, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk2
	{fnum::knight_walk3, 54, fnum::knight_walk4, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk3
	{fnum::knight_walk4, 55, fnum::knight_walk5, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk4
	{fnum::knight_walk5, 56, fnum::knight_walk6, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk5
	{fnum::knight_walk6, 57, fnum::knight_walk7, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk6
	{fnum::knight_walk7, 58, fnum::knight_walk8, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk7
	{fnum::knight_walk8, 59, fnum::knight_walk9, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk8
	{fnum::knight_walk9, 60, fnum::knight_walk10, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk9
	{fnum::knight_walk10, 61, fnum::knight_walk11, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk10
	{fnum::knight_walk11, 62, fnum::knight_walk12, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk11
	{fnum::knight_walk12, 63, fnum::knight_walk13, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk12
	{fnum::knight_walk13, 64, fnum::knight_walk14, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk13
	{fnum::knight_walk14, 65, fnum::knight_walk1, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk14

	// orig_mon_knight.qc:88
	{fnum::knight_run1, 9, fnum::knight_run2, [] (Ent self) { qc::kn_idle_sound (self); qc::ai_run (16.0f); }}, // $runb1
	{fnum::knight_run2, 10, fnum::knight_run3, [] (Ent) { qc::ai_run (20.0f); }}, // $runb2
	{fnum::knight_run3, 11, fnum::knight_run4, [] (Ent) { qc::ai_run (13.0f); }}, // $runb3
	{fnum::knight_run4, 12, fnum::knight_run5, [] (Ent) { qc::ai_run (7.0f); }}, // $runb4
	{fnum::knight_run5, 13, fnum::knight_run6, [] (Ent) { qc::ai_run (16.0f); }}, // $runb5
	{fnum::knight_run6, 14, fnum::knight_run7, [] (Ent) { qc::ai_run (20.0f); }}, // $runb6
	{fnum::knight_run7, 15, fnum::knight_run8, [] (Ent) { qc::ai_run (14.0f); }}, // $runb7
	{fnum::knight_run8, 16, fnum::knight_run1, [] (Ent) { qc::ai_run (6.0f); }}, // $runb8

	// orig_mon_knight.qc:99
	{fnum::knight_runatk1, 17, fnum::knight_runatk2, knight_runatk1_act}, // $runattack1
	{fnum::knight_runatk2, 18, fnum::knight_runatk3, [] (Ent self) { qc::ai_charge_side (self); }}, // $runattack2
	{fnum::knight_runatk3, 19, fnum::knight_runatk4, [] (Ent self) { qc::ai_charge_side (self); }}, // $runattack3
	{fnum::knight_runatk4, 20, fnum::knight_runatk5, [] (Ent self) { qc::ai_charge_side (self); }}, // $runattack4
	{fnum::knight_runatk5, 21, fnum::knight_runatk6, [] (Ent) { qc::ai_melee_side (); }}, // $runattack5
	{fnum::knight_runatk6, 22, fnum::knight_runatk7, [] (Ent) { qc::ai_melee_side (); }}, // $runattack6
	{fnum::knight_runatk7, 23, fnum::knight_runatk8, [] (Ent) { qc::ai_melee_side (); }}, // $runattack7
	{fnum::knight_runatk8, 24, fnum::knight_runatk9, [] (Ent) { qc::ai_melee_side (); }}, // $runattack8
	{fnum::knight_runatk9, 25, fnum::knight_runatk10, [] (Ent) { qc::ai_melee_side (); }}, // $runattack9
	{fnum::knight_runatk10, 26, fnum::knight_runatk11, [] (Ent self) { qc::ai_charge_side (self); }}, // $runattack10
	{fnum::knight_runatk11, 27, fnum::knight_run1, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $runattack11

	// orig_mon_knight.qc:118
	{fnum::knight_atk1, 42, fnum::knight_atk2, knight_atk1_act}, // $attackb1
	{fnum::knight_atk2, 43, fnum::knight_atk3, [] (Ent self) { qc::ai_charge (self, 7.0f); }}, // $attackb2
	{fnum::knight_atk3, 44, fnum::knight_atk4, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attackb3
	{fnum::knight_atk4, 45, fnum::knight_atk5, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attackb4
	{fnum::knight_atk5, 46, fnum::knight_atk6, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $attackb5
	{fnum::knight_atk6, 47, fnum::knight_atk7, [] (Ent self) { qc::ai_charge (self, 4.0f); qc::ai_melee (); }}, // $attackb6
	{fnum::knight_atk7, 48, fnum::knight_atk8, [] (Ent self) { qc::ai_charge (self, 1.0f); qc::ai_melee (); }}, // $attackb7
	{fnum::knight_atk8, 49, fnum::knight_atk9, [] (Ent self) { qc::ai_charge (self, 3.0f); qc::ai_melee (); }}, // $attackb8
	{fnum::knight_atk9, 50, fnum::knight_atk10, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $attackb9
	{fnum::knight_atk10, 51, fnum::knight_run1, [] (Ent self) { qc::ai_charge (self, 5.0f); }}, // $attackb10

	// orig_mon_knight.qc:139
	{fnum::knight_pain1, 28, fnum::knight_pain2}, // $pain1
	{fnum::knight_pain2, 29, fnum::knight_pain3}, // $pain2
	{fnum::knight_pain3, 30, fnum::knight_run1}, // $pain3

	// orig_mon_knight.qc:143
	{fnum::knight_painb1, 31, fnum::knight_painb2, [] (Ent self) { qc::ai_painforward (self, 0.0f); }}, // $painb1
	{fnum::knight_painb2, 32, fnum::knight_painb3, [] (Ent self) { qc::ai_painforward (self, 3.0f); }}, // $painb2
	{fnum::knight_painb3, 33, fnum::knight_painb4}, // $painb3
	{fnum::knight_painb4, 34, fnum::knight_painb5}, // $painb4
	{fnum::knight_painb5, 35, fnum::knight_painb6, [] (Ent self) { qc::ai_painforward (self, 2.0f); }}, // $painb5
	{fnum::knight_painb6, 36, fnum::knight_painb7, [] (Ent self) { qc::ai_painforward (self, 4.0f); }}, // $painb6
	{fnum::knight_painb7, 37, fnum::knight_painb8, [] (Ent self) { qc::ai_painforward (self, 2.0f); }}, // $painb7
	{fnum::knight_painb8, 38, fnum::knight_painb9, [] (Ent self) { qc::ai_painforward (self, 5.0f); }}, // $painb8
	{fnum::knight_painb9, 39, fnum::knight_painb10, [] (Ent self) { qc::ai_painforward (self, 5.0f); }}, // $painb9
	{fnum::knight_painb10, 40, fnum::knight_painb11, [] (Ent self) { qc::ai_painforward (self, 0.0f); }}, // $painb10
	{fnum::knight_painb11, 41, fnum::knight_run1}, // $painb11

	// orig_mon_knight.qc:184
	{fnum::knight_bow1, 66, fnum::knight_bow2, [] (Ent) { qc::ai_turn (); }}, // $kneel1
	{fnum::knight_bow2, 67, fnum::knight_bow3, [] (Ent) { qc::ai_turn (); }}, // $kneel2
	{fnum::knight_bow3, 68, fnum::knight_bow4, [] (Ent) { qc::ai_turn (); }}, // $kneel3
	{fnum::knight_bow4, 69, fnum::knight_bow5, [] (Ent) { qc::ai_turn (); }}, // $kneel4
	{fnum::knight_bow5, 70, fnum::knight_bow5, [] (Ent) { qc::ai_turn (); }}, // $kneel5
	{fnum::knight_bow6, 69, fnum::knight_bow7, [] (Ent) { qc::ai_turn (); }}, // $kneel4
	{fnum::knight_bow7, 68, fnum::knight_bow8, [] (Ent) { qc::ai_turn (); }}, // $kneel3
	{fnum::knight_bow8, 67, fnum::knight_bow9, [] (Ent) { qc::ai_turn (); }}, // $kneel2
	{fnum::knight_bow9, 66, fnum::knight_bow10, [] (Ent) { qc::ai_turn (); }}, // $kneel1
	{fnum::knight_bow10, 52, fnum::knight_walk1, [] (Ent) { qc::ai_turn (); }}, // $walk1

	// orig_mon_knight.qc:199
	{fnum::knight_die1, 75, fnum::knight_die2}, // $death1
	{fnum::knight_die2, 76, fnum::knight_die3}, // $death2
	{fnum::knight_die3, 77, fnum::knight_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::knight_die4, 78, fnum::knight_die5}, // $death4
	{fnum::knight_die5, 79, fnum::knight_die6}, // $death5
	{fnum::knight_die6, 80, fnum::knight_die7}, // $death6
	{fnum::knight_die7, 81, fnum::knight_die8}, // $death7
	{fnum::knight_die8, 82, fnum::knight_die9}, // $death8
	{fnum::knight_die9, 83, fnum::knight_die10}, // $death9
	{fnum::knight_die10, 84, fnum::knight_die10, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death10

	// orig_mon_knight.qc:212
	{fnum::knight_dieb1, 85, fnum::knight_dieb2}, // $deathb1
	{fnum::knight_dieb2, 86, fnum::knight_dieb3}, // $deathb2
	{fnum::knight_dieb3, 87, fnum::knight_dieb4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::knight_dieb4, 88, fnum::knight_dieb5}, // $deathb4
	{fnum::knight_dieb5, 89, fnum::knight_dieb6}, // $deathb5
	{fnum::knight_dieb6, 90, fnum::knight_dieb7}, // $deathb6
	{fnum::knight_dieb7, 91, fnum::knight_dieb8}, // $deathb7
	{fnum::knight_dieb8, 92, fnum::knight_dieb9}, // $deathb8
	{fnum::knight_dieb9, 93, fnum::knight_dieb10}, // $deathb9
	{fnum::knight_dieb10, 94, fnum::knight_dieb11}, // $deathb10
	{fnum::knight_dieb11, 95, fnum::knight_dieb11, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $deathb11
};
// clang-format on
extern const game::FrameTable orig_mon_knight_frames {frames_orig_mon_knight, (int)Q_COUNTOF (frames_orig_mon_knight)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void kn_idle_sound ()
{
	float* const qg = qcvm->globals;
	qc::kn_idle_sound (game::self ());
	QCPP_DONEG ();
}
void knight_pain ()
{
	float* const qg = qcvm->globals;
	qc::knight_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void knight_die ()
{
	float* const qg = qcvm->globals;
	qc::knight_die ();
	QCPP_DONEG ();
}
void knight_pause ()
{
	float* const qg = qcvm->globals;
	qc::knight_pause (game::self ());
	QCPP_DONEG ();
}
void knight_pause1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_pause1 (game::self ());
	QCPP_DONEG ();
}
void monster_knight ()
{
	float* const qg = qcvm->globals;
	qc::monster_knight ();
	QCPP_DONEG ();
}
} // namespace qct
