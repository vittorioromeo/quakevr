// ad_mon_xmas_raindeer.cpp -- the game code of QuakeC's ad/ad_mon_xmas_raindeer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_xmas.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_misc.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_xmas_raindeer.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_raind_idlefeet1 = 18190;
constexpr int ad_raind_idlefeet2 = 18191;
constexpr int ad_raind_idlefeet3 = 18192;
constexpr int ad_raind_idlefeet4 = 18193;
constexpr int ad_raind_idlefeet5 = 18194;
constexpr int ad_raind_idlefeet6 = 18195;
constexpr int ad_raind_idlefeet7 = 18196;
constexpr int ad_raind_stand1 = 18197;
constexpr int ad_raind_stand2 = 18198;
constexpr int ad_raind_stand3 = 18199;
constexpr int ad_raind_stand4 = 18200;
constexpr int ad_raind_stand5 = 18201;
constexpr int ad_raind_stand6 = 18202;
constexpr int ad_raind_stand7 = 18203;
constexpr int ad_raind_stand8 = 18204;
constexpr int ad_raind_walk1 = 18205;
constexpr int ad_raind_walk2 = 18206;
constexpr int ad_raind_walk3 = 18207;
constexpr int ad_raind_walk4 = 18208;
constexpr int ad_raind_walk5 = 18209;
constexpr int ad_raind_walk6 = 18210;
constexpr int ad_raind_walk7 = 18211;
constexpr int ad_raind_walk8 = 18212;
constexpr int ad_raind_run1 = 18213;
constexpr int ad_raind_run2 = 18214;
constexpr int ad_raind_run3 = 18215;
constexpr int ad_raind_run4 = 18216;
constexpr int ad_raind_run5 = 18217;
constexpr int ad_raind_run6 = 18218;
constexpr int ad_raind_run7 = 18219;
constexpr int ad_raind_run8 = 18220;
constexpr int ad_raind_melee = 18221;
constexpr int ad_raind_ram1 = 18222;
constexpr int ad_raind_ram2 = 18223;
constexpr int ad_raind_ram3 = 18224;
constexpr int ad_raind_ram4 = 18225;
constexpr int ad_raind_attack = 18226;
constexpr int ad_raind_shoot1 = 18227;
constexpr int ad_raind_shoot2 = 18228;
constexpr int ad_raind_shoot3 = 18229;
constexpr int ad_raind_shoot4 = 18230;
constexpr int ad_raind_shoot5 = 18231;
constexpr int ad_raind_shoot6 = 18232;
constexpr int ad_raind_shoot7 = 18233;
constexpr int ad_raind_shoot8 = 18234;
constexpr int ad_raind_pain1 = 18235;
constexpr int ad_raind_pain2 = 18236;
constexpr int ad_raind_pain3 = 18237;
constexpr int ad_raind_pain4 = 18238;
constexpr int ad_raind_pain = 18239;
constexpr int ad_raind_explode = 18240;
constexpr int ad_raind_die = 18241;
constexpr int ad_raind_deadbody = 18242;
constexpr int ad_monster_xmas_raindeer = 18243;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_xmas_gib_rdleg1_mdl {69732}; // "progs/xmas/gib_rdleg1.mdl"
constexpr game::StrImm progs_xmas_gib_rdrockpack_mdl {69733}; // "progs/xmas/gib_rdrockpack.mdl"
constexpr game::StrImm progs_xmas_h_raindeer_mdl {69731}; // "progs/xmas/h_raindeer.mdl"
constexpr game::StrImm progs_xmas_mon_raindeer_mdl {69730}; // "progs/xmas/mon_raindeer.mdl"
constexpr game::StrImm was_trampled_by_a_raindeer_nl {69737}; // " was trampled by a Raindeer\n"
constexpr game::StrImm xmas_raindeer_attack1_wav {69722}; // "xmas/raindeer/attack1.wav"
constexpr game::StrImm xmas_raindeer_attack2_wav {69723}; // "xmas/raindeer/attack2.wav"
constexpr game::StrImm xmas_raindeer_death_wav {69736}; // "xmas/raindeer/death.wav"
constexpr game::StrImm xmas_raindeer_hit_wav {67648}; // "xmas/raindeer/hit.wav"
constexpr game::StrImm xmas_raindeer_idle_wav {69734}; // "xmas/raindeer/idle.wav"
constexpr game::StrImm xmas_raindeer_sight_wav {69735}; // "xmas/raindeer/sight.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_xmas_raindeer.qc:28
void ad_raind_idlefeet1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_idlefeet1);
	// void() ad_raind_idlefeet1 = [ $idlefeet1, ad_raind_idlefeet2 ] {ad_monster_footstep(ad_FALSE);ad_ai_stand();};
	game::self ().state (4.0f, G->ad_raind_idlefeet2);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:29
void ad_raind_idlefeet2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_idlefeet2);
	// void() ad_raind_idlefeet2 = [ $idlefeet2, ad_raind_idlefeet3 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_raind_idlefeet3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:30
void ad_raind_idlefeet3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_idlefeet3);
	// void() ad_raind_idlefeet3 = [ $idlefeet3, ad_raind_idlefeet4 ] {ad_monster_footstep(ad_FALSE);ad_ai_stand();};
	game::self ().state (6.0f, G->ad_raind_idlefeet4);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:31
void ad_raind_idlefeet4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_idlefeet4);
	// void() ad_raind_idlefeet4 = [ $idlefeet4, ad_raind_idlefeet5 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_raind_idlefeet5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:32
void ad_raind_idlefeet5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_idlefeet5);
	// void() ad_raind_idlefeet5 = [ $idlefeet5, ad_raind_idlefeet6 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_raind_idlefeet6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:33
void ad_raind_idlefeet6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_idlefeet6);
	// void() ad_raind_idlefeet6 = [ $idlefeet6, ad_raind_idlefeet7 ] {ad_ai_stand();};
	game::self ().state (9.0f, G->ad_raind_idlefeet7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:34
void ad_raind_idlefeet7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_idlefeet7);
	// void() ad_raind_idlefeet7 = [ $idlefeet7, ad_raind_stand1 ] {ad_ai_stand();};
	game::self ().state (10.0f, G->ad_raind_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:37
void ad_raind_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_stand1);
	// void() ad_raind_stand1 = [ $stand1, ad_raind_stand2 ] { ad_monster_idle_sound();ad_ai_stand();};
	game::self ().state (11.0f, G->ad_raind_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:38
void ad_raind_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_stand2);
	// void() ad_raind_stand2 = [ $stand1, ad_raind_stand3 ] {ad_ai_stand();};
	game::self ().state (11.0f, G->ad_raind_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:39
void ad_raind_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_stand3);
	// void() ad_raind_stand3 = [ $stand2, ad_raind_stand4 ] {ad_ai_stand();};
	game::self ().state (12.0f, G->ad_raind_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:40
void ad_raind_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_stand4);
	// void() ad_raind_stand4 = [ $stand2, ad_raind_stand5 ] {ad_ai_stand();};
	game::self ().state (12.0f, G->ad_raind_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:41
void ad_raind_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_stand5);
	// void() ad_raind_stand5 = [ $stand3, ad_raind_stand6 ] {ad_ai_stand();};
	game::self ().state (13.0f, G->ad_raind_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:42
void ad_raind_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_stand6);
	// void() ad_raind_stand6 = [ $stand3, ad_raind_stand7 ] {ad_ai_stand();};
	game::self ().state (13.0f, G->ad_raind_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:43
void ad_raind_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_stand7);
	// void() ad_raind_stand7 = [ $stand4, ad_raind_stand8 ] {ad_ai_stand();};
	game::self ().state (14.0f, G->ad_raind_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_raindeer.qc:44
void ad_raind_stand8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_stand8);
	// void() ad_raind_stand8 = [ $stand4, ad_raind_stand1 ] {
	self.state (14.0f, G->ad_raind_stand1);
	// self.ad_idlebusy = ad_FALSE;
	self.set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) self.think = ad_raind_idlefeet1;
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		self.set (&qfields::think, G->ad_raind_idlefeet1);
	}
	// };
}

// ad/ad_mon_xmas_raindeer.qc:50
void ad_raind_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_walk1);
	// void() ad_raind_walk1 = [ $run5, ad_raind_walk2 ] {ad_monster_idle_sound();ad_ai_walk(8);};
	game::self ().state (19.0f, G->ad_raind_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_xmas_raindeer.qc:51
void ad_raind_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_walk2);
	// void() ad_raind_walk2 = [ $run6, ad_raind_walk3 ] {ad_ai_walk(5);};
	game::self ().state (20.0f, G->ad_raind_walk3);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_xmas_raindeer.qc:52
void ad_raind_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_walk3);
	// void() ad_raind_walk3 = [ $run7, ad_raind_walk4 ] {ad_ai_walk(10);};
	game::self ().state (21.0f, G->ad_raind_walk4);
	qc::ad_ai_walk (10.0f);
}

// ad/ad_mon_xmas_raindeer.qc:53
void ad_raind_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_walk4);
	// void() ad_raind_walk4 = [ $run8, ad_raind_walk5 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	game::self ().state (22.0f, G->ad_raind_walk5);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_xmas_raindeer.qc:54
void ad_raind_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_walk5);
	// void() ad_raind_walk5 = [ $run1, ad_raind_walk6 ] {ad_ai_walk(8);};
	game::self ().state (15.0f, G->ad_raind_walk6);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_xmas_raindeer.qc:55
void ad_raind_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_walk6);
	// void() ad_raind_walk6 = [ $run2, ad_raind_walk7 ] {ad_ai_walk(13);};
	game::self ().state (16.0f, G->ad_raind_walk7);
	qc::ad_ai_walk (13.0f);
}

// ad/ad_mon_xmas_raindeer.qc:56
void ad_raind_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_walk7);
	// void() ad_raind_walk7 = [ $run3, ad_raind_walk8 ] {ad_ai_walk(5);};
	game::self ().state (17.0f, G->ad_raind_walk8);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_xmas_raindeer.qc:57
void ad_raind_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_walk8);
	// void() ad_raind_walk8 = [ $run4, ad_raind_walk1 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(8);};
	game::self ().state (18.0f, G->ad_raind_walk1);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_xmas_raindeer.qc:60
void ad_raind_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_run1);
	// void() ad_raind_run1 = [ $run5, ad_raind_run2 ] {ad_monster_idle_sound();ad_ai_run(15);};
	game::self ().state (19.0f, G->ad_raind_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (15.0f);
}

// ad/ad_mon_xmas_raindeer.qc:61
void ad_raind_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_run2);
	// void() ad_raind_run2 = [ $run6, ad_raind_run3 ] {ad_ai_run(10);};
	game::self ().state (20.0f, G->ad_raind_run3);
	qc::ad_ai_run (10.0f);
}

// ad/ad_mon_xmas_raindeer.qc:62
void ad_raind_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_run3);
	// void() ad_raind_run3 = [ $run7, ad_raind_run4 ] {ad_ai_run(20);};
	game::self ().state (21.0f, G->ad_raind_run4);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_xmas_raindeer.qc:63
void ad_raind_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_run4);
	// void() ad_raind_run4 = [ $run8, ad_raind_run5 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(10);};
	game::self ().state (22.0f, G->ad_raind_run5);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (10.0f);
}

// ad/ad_mon_xmas_raindeer.qc:64
void ad_raind_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_run5);
	// void() ad_raind_run5 = [ $run1, ad_raind_run6 ] {ad_ai_run(15);};
	game::self ().state (15.0f, G->ad_raind_run6);
	qc::ad_ai_run (15.0f);
}

// ad/ad_mon_xmas_raindeer.qc:65
void ad_raind_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_run6);
	// void() ad_raind_run6 = [ $run2, ad_raind_run7 ] {ad_ai_run(25);};
	game::self ().state (16.0f, G->ad_raind_run7);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_xmas_raindeer.qc:66
void ad_raind_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_run7);
	// void() ad_raind_run7 = [ $run3, ad_raind_run8 ] {ad_ai_run(10);};
	game::self ().state (17.0f, G->ad_raind_run8);
	qc::ad_ai_run (10.0f);
}

// ad/ad_mon_xmas_raindeer.qc:67
void ad_raind_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_run8);
	// void() ad_raind_run8 = [ $run4, ad_raind_run1 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(15);};
	game::self ().state (18.0f, G->ad_raind_run1);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (15.0f);
}

// ad/ad_mon_xmas_raindeer.qc:73
void ad_raind_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_melee);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_charge(10);
	qc::ad_ai_charge (game::self (), 10.0f);
	// ad_ai_damagebreakable(20);
	qc::ad_ai_damagebreakable (20.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEERAINDEER,ad_FALSE), ad_FALSE, ad_FALSE)) return; // AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (592308, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	// sound(self, ad_CHAN_WEAPON, self.ad_pain_sound, ad_TRUE, ad_TRUE);
	qc::sound (G->self, G->TRUE_, Str (QI (E (G->self)->ad_pain_sound.bits ())), G->TRUE_, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 3;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_xmas_raindeer.qc:98
void ad_raind_ram1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_ram1);
	// void() ad_raind_ram1 = [ $rattack1, ad_raind_ram2 ] {ad_ai_charge(10);};
	self.state (0.0f, G->ad_raind_ram2);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_xmas_raindeer.qc:99
void ad_raind_ram2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_ram2);
	// void() ad_raind_ram2 = [ $rattack2, ad_raind_ram3 ] {ad_raind_melee();};
	game::self ().state (1.0f, G->ad_raind_ram3);
	qc::ad_raind_melee ();
}

// ad/ad_mon_xmas_raindeer.qc:100
void ad_raind_ram3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_ram3);
	// void() ad_raind_ram3 = [ $rattack3, ad_raind_ram4 ] {ad_ai_charge(5);};
	self.state (2.0f, G->ad_raind_ram4);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_xmas_raindeer.qc:101
void ad_raind_ram4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_ram4);
	float t0, t1;
	// void() ad_raind_ram4 = [ $rattack4, ad_raind_run1 ] {
	self.state (3.0f, G->ad_raind_run1);
	// if (ad_ai_checkmelee(ad_MONAI_MELEERAINDEER,ad_FALSE) && self.enemy.health > 0) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_TD_FROM_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.health > 0) self.think = ad_raind_ram1;
		if (self->health > 0.0f)
		{
			self.set (&qfields::think, G->ad_raind_ram1);
		}
		// };
	}
}

// ad/ad_mon_xmas_raindeer.qc:112
void ad_raind_attack (Ent self, glm::vec3 ad_sideofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_attack);
	int t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_RAINDROCK + (ad_skill * ad_SPEED_RAINDROCKSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// if (self.lefty == 0)
	if (self->lefty == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "xmas/raindeer/attack1.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::xmas_raindeer_attack1_wav, 1.0f, G->TRUE_);
		// else
		// sound (self, ad_CHAN_WEAPON, "xmas/raindeer/attack2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->TRUE_, qstr::xmas_raindeer_attack2_wav, 1.0f, G->TRUE_);
		// self.lefty = 1 - self.lefty;
	}
	self.set (&qfields::lefty, 1.0f - self->lefty);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_sideofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_sideofs);
	// ad_vec = v_right*(ad_sideofs_x+(random()*10));
	t0 = QI (qbi::random () * 10.0f);
	ad_vec = G->v_right * (ad_sideofs.x + QF (t0));
	// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
	ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_RAINDEER, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_RAINDEER, self->ad_attack_speed);
	// };
}

// ad/ad_mon_xmas_raindeer.qc:140
void ad_raind_shoot1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_shoot1);
	// void() ad_raind_shoot1 = [ $rattack1, ad_raind_shoot2 ] {ad_ai_face();};
	self.state (0.0f, G->ad_raind_shoot2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_xmas_raindeer.qc:141
void ad_raind_shoot2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_shoot2);
	// void() ad_raind_shoot2 = [ $rattack2, ad_raind_shoot3 ] {};
	game::self ().state (1.0f, G->ad_raind_shoot3);
}

// ad/ad_mon_xmas_raindeer.qc:142
void ad_raind_shoot3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_shoot3);
	// void() ad_raind_shoot3 = [ $rattack3, ad_raind_shoot4 ] {ad_ai_face();};
	self.state (2.0f, G->ad_raind_shoot4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_xmas_raindeer.qc:143
void ad_raind_shoot4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_shoot4);
	float t0;
	// void() ad_raind_shoot4 = [ $rattack4, ad_raind_shoot5 ] {
	self.state (3.0f, G->ad_raind_shoot5);
	// if (ad_skill < ad_SKILL_HARD) {
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		// self.think = ad_raind_run1;
		self.set (&qfields::think, G->ad_raind_run1);
		// if (random() < 0.5) ad_raind_attack('-2 -12 12');
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::ad_raind_attack (self, glm::vec3 (-2.0f, -12.0f, 12.0f));
			// else ad_raind_attack('-2 12 12');
			return;
		}
		qc::ad_raind_attack (self, glm::vec3 (-2.0f, 12.0f, 12.0f));
		// };
		return;
	}
	// else ad_raind_attack('-2 -12 12');
	qc::ad_raind_attack (self, glm::vec3 (-2.0f, -12.0f, 12.0f));
	// };
}

// ad/ad_mon_xmas_raindeer.qc:153
void ad_raind_shoot5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_shoot5);
	// void() ad_raind_shoot5 = [ $rattack1, ad_raind_shoot6 ] {ad_ai_face();};
	self.state (0.0f, G->ad_raind_shoot6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_xmas_raindeer.qc:154
void ad_raind_shoot6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_shoot6);
	// void() ad_raind_shoot6 = [ $rattack2, ad_raind_shoot7 ] {};
	game::self ().state (1.0f, G->ad_raind_shoot7);
}

// ad/ad_mon_xmas_raindeer.qc:155
void ad_raind_shoot7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_shoot7);
	// void() ad_raind_shoot7 = [ $rattack3, ad_raind_shoot8 ] {ad_ai_face();};
	self.state (2.0f, G->ad_raind_shoot8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_xmas_raindeer.qc:156
void ad_raind_shoot8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_shoot8);
	// void() ad_raind_shoot8 = [ $rattack4, ad_raind_run1 ] {
	self.state (3.0f, G->ad_raind_run1);
	// ad_raind_attack('-2 12 12');
	qc::ad_raind_attack (self, glm::vec3 (-2.0f, 12.0f, 12.0f));
	// };
}

// ad/ad_mon_xmas_raindeer.qc:163
void ad_raind_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_pain1);
	// void() ad_raind_pain1 = [ $rattack1, ad_raind_pain2 ] {};
	game::self ().state (0.0f, G->ad_raind_pain2);
}

// ad/ad_mon_xmas_raindeer.qc:164
void ad_raind_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_pain2);
	// void() ad_raind_pain2 = [ $rattack2, ad_raind_pain3 ] {ad_ai_pain(4);};
	game::self ().state (1.0f, G->ad_raind_pain3);
	qc::ad_ai_pain (game::self (), 4.0f);
}

// ad/ad_mon_xmas_raindeer.qc:165
void ad_raind_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_pain3);
	// void() ad_raind_pain3 = [ $rattack3, ad_raind_pain4 ] {};
	game::self ().state (2.0f, G->ad_raind_pain4);
}

// ad/ad_mon_xmas_raindeer.qc:166
void ad_raind_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_pain4);
	// void() ad_raind_pain4 = [ $rattack4, ad_raind_run1 ] {};
	game::self ().state (3.0f, G->ad_raind_run1);
}

// ad/ad_mon_xmas_raindeer.qc:170
void ad_raind_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_raind_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_raind_pain1 ();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.6;
			self.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_raind_pain1 ();
			qc::ad_raind_pain1 ();
		}
		// };
	}
}

// ad/ad_mon_xmas_raindeer.qc:191
void ad_raind_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_explode);
	int t0;
	// ad_entity_hide (self);
	qc::ad_entity_hide (G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	// if (self.ad_death_dmg > 0)
	if (E (G->self)->ad_death_dmg > 0.0f)
	{
		// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	}
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound);
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
	                       E (G->self)->origin,
	                       Str (QI (E (G->self)->ad_death_sound.bits ())));
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_ThrowGib(4, 2 + rint(random()*4));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
	qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
	// ad_ThrowGib(5, 2 + rint(random()*4));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
	qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
	// ad_ThrowGib(25, 1);
	qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	// ad_ThrowGib(11, 2 + rint(random()*2));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 11.0f, QF (t0));
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	game::self ().set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(12, rint(random()*2));
	qc::ad_ThrowGib (game::self (), 12.0f, qbi::rint (qbi::random () * 2.0f));
	// };
}

// ad/ad_mon_xmas_raindeer.qc:224
void ad_raind_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound (self, ad_CHAN_BODY, self.ad_death_sound, 1, ad_ATTN_NORM);
	F (OFS_PARM2) = E (G->self)->ad_death_sound.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (592589, 5, qct::sound);
	// ad_raind_explode();
	qc::ad_raind_explode ();
	// };
}

// ad/ad_mon_xmas_raindeer.qc:235
void ad_raind_deadbody ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_deadbody);
	float t0;
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// ad_monster_bbox();
	qc::ad_monster_bbox (game::self ());
	// self.frame = $altar1;
	game::self ().set (&qfields::frame, 23.0f);
	// self.ad_exactskin = self.skin = 1;
	game::self ().set (&qfields::skin, 1.0f);
	game::self ().set (&qfields::ad_exactskin, 1.0f);
	// self.ad_gib2mdl = self.ad_gib1mdl;
	game::self ().set (&qfields::ad_gib2mdl, E (G->self)->ad_gib1mdl);
	// if (random() < 0.5) self.ad_gib3mdl = self.ad_gib1mdl;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib3mdl, E (G->self)->ad_gib1mdl);
	}
	// if (random() < 0.5) self.ad_gib4mdl = self.ad_gib1mdl;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib4mdl, E (G->self)->ad_gib1mdl);
	}
	// ad_misc_deadbody_setup();
	qc::ad_misc_deadbody_setup ();
	// };
}

// ad/ad_mon_xmas_raindeer.qc:253
void ad_monster_xmas_raindeer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_xmas_raindeer);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/xmas/mon_raindeer.mdl";  // Brown meat
	game::self ().set (&qfields::mdl, qstr::progs_xmas_mon_raindeer_mdl);
	// self.ad_headmdl = "progs/xmas/h_raindeer.mdl";  // Bloody meat
	game::self ().set (&qfields::ad_headmdl, qstr::progs_xmas_h_raindeer_mdl);
	// self.ad_gib1mdl = "progs/xmas/gib_rdleg1.mdl";  // Bloody stump
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_xmas_gib_rdleg1_mdl);
	// self.ad_gib2mdl = "progs/xmas/gib_rdrockpack.mdl"; // Rocket backpack
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_xmas_gib_rdrockpack_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_RAIND); // Snowy Rockets
	bi::precache_model (Str (G->ad_MODEL_PROJ_RAIND));
	// precache_model (self.ad_gib1mdl);  // Legs
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);  // Rocket Packs
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// self.ad_idle_sound = "xmas/raindeer/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::xmas_raindeer_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// self.ad_sight_sound = "xmas/raindeer/sight.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::xmas_raindeer_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound ("xmas/raindeer/attack1.wav");
	bi::precache_sound (qstr::xmas_raindeer_attack1_wav);
	// precache_sound ("xmas/raindeer/attack2.wav");
	bi::precache_sound (qstr::xmas_raindeer_attack2_wav);
	// self.ad_pain_sound = "xmas/raindeer/hit.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::xmas_raindeer_hit_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// self.ad_death_sound = "xmas/raindeer/death.wav";
	game::self ().set (&qfields::ad_death_sound, qstr::xmas_raindeer_death_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (E (G->self)->ad_death_sound);
	// if (self.spawnflags & ad_MON_RAINDEER_DEAD) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// ad_raind_deadbody(); return;
		qc::ad_raind_deadbody ();
		return;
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
	// if (self.health < 1) self.health = 200;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 200.0f);
	}
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_RAINDEER;
	if (E (G->self)->ad_death_dmg < 1.0f)
	{
		game::self ().set (&qfields::ad_death_dmg, G->VR_MELEE_JUMP_);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	game::self ().set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;    // Still in one piece
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Light pain threshold
	game::self ().set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	game::self ().set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small sounding feet
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_attack_explosive = ad_TRUE;  // Has explosive attack
	game::self ().set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Not Supported
	game::self ().set (&qfields::ad_poisonous, 0.0f);
	// self.ad_meleeoffset = '24 0 20';  // Antler attack offset
	game::self ().set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 20.0f));
	// self.lefty = 0;      // Cycle attack sounds
	game::self ().set (&qfields::lefty, 0.0f);
	// self.ad_deathstring = " was trampled by a Raindeer\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_trampled_by_a_raindeer_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_RaindeerCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_RaindeerCheckAttack);
	// self.ad_th_stand = ad_raind_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_raind_stand1);
	// self.ad_th_walk = ad_raind_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_raind_walk1);
	// self.ad_th_run = ad_raind_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_raind_run1);
	// self.ad_th_melee = ad_raind_ram1;
	game::self ().set (&qfields::ad_th_melee, G->ad_raind_ram1);
	// self.ad_th_missile = ad_raind_shoot1;
	game::self ().set (&qfields::ad_th_missile, G->ad_raind_shoot1);
	// self.ad_th_pain = ad_raind_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_raind_pain);
	// self.ad_th_die = ad_raind_die;
	game::self ().set (&qfields::ad_th_die, G->ad_raind_die);
	// self.ad_classtype = ad_CT_MONRAINDEER;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONRAINDEER);
	// self.ad_classgroup = ad_CG_XMAS;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_XMAS);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_raind_idlefeet1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_idlefeet1 ();
	QCPP_DONEG ();
}
void ad_raind_idlefeet2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_idlefeet2 ();
	QCPP_DONEG ();
}
void ad_raind_idlefeet3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_idlefeet3 ();
	QCPP_DONEG ();
}
void ad_raind_idlefeet4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_idlefeet4 ();
	QCPP_DONEG ();
}
void ad_raind_idlefeet5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_idlefeet5 ();
	QCPP_DONEG ();
}
void ad_raind_idlefeet6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_idlefeet6 ();
	QCPP_DONEG ();
}
void ad_raind_idlefeet7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_idlefeet7 ();
	QCPP_DONEG ();
}
void ad_raind_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_stand1 ();
	QCPP_DONEG ();
}
void ad_raind_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_stand2 ();
	QCPP_DONEG ();
}
void ad_raind_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_stand3 ();
	QCPP_DONEG ();
}
void ad_raind_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_stand4 ();
	QCPP_DONEG ();
}
void ad_raind_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_stand5 ();
	QCPP_DONEG ();
}
void ad_raind_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_stand6 ();
	QCPP_DONEG ();
}
void ad_raind_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_stand7 ();
	QCPP_DONEG ();
}
void ad_raind_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_stand8 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_walk1 ();
	QCPP_DONEG ();
}
void ad_raind_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_walk2 ();
	QCPP_DONEG ();
}
void ad_raind_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_walk3 ();
	QCPP_DONEG ();
}
void ad_raind_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_walk4 ();
	QCPP_DONEG ();
}
void ad_raind_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_walk5 ();
	QCPP_DONEG ();
}
void ad_raind_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_walk6 ();
	QCPP_DONEG ();
}
void ad_raind_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_walk7 ();
	QCPP_DONEG ();
}
void ad_raind_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_walk8 ();
	QCPP_DONEG ();
}
void ad_raind_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_run1 ();
	QCPP_DONEG ();
}
void ad_raind_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_run2 ();
	QCPP_DONEG ();
}
void ad_raind_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_run3 ();
	QCPP_DONEG ();
}
void ad_raind_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_run4 ();
	QCPP_DONEG ();
}
void ad_raind_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_run5 ();
	QCPP_DONEG ();
}
void ad_raind_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_run6 ();
	QCPP_DONEG ();
}
void ad_raind_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_run7 ();
	QCPP_DONEG ();
}
void ad_raind_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_run8 ();
	QCPP_DONEG ();
}
void ad_raind_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_melee ();
	QCPP_DONEG ();
}
void ad_raind_ram1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_ram1 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_ram2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_ram2 ();
	QCPP_DONEG ();
}
void ad_raind_ram3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_ram3 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_ram4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_ram4 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_attack ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_attack (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_raind_shoot1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_shoot1 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_shoot2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_shoot2 ();
	QCPP_DONEG ();
}
void ad_raind_shoot3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_shoot3 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_shoot4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_shoot4 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_shoot5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_shoot5 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_shoot6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_shoot6 ();
	QCPP_DONEG ();
}
void ad_raind_shoot7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_shoot7 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_shoot8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_shoot8 (game::self ());
	QCPP_DONEG ();
}
void ad_raind_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_pain1 ();
	QCPP_DONEG ();
}
void ad_raind_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_pain2 ();
	QCPP_DONEG ();
}
void ad_raind_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_pain3 ();
	QCPP_DONEG ();
}
void ad_raind_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_pain4 ();
	QCPP_DONEG ();
}
void ad_raind_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_raind_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_explode ();
	QCPP_DONEG ();
}
void ad_raind_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_die ();
	QCPP_DONEG ();
}
void ad_raind_deadbody ()
{
	float* const qg = qcvm->globals;
	qc::ad_raind_deadbody ();
	QCPP_DONEG ();
}
void ad_monster_xmas_raindeer ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_xmas_raindeer ();
	QCPP_DONEG ();
}
} // namespace qct
