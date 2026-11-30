// ad_mon_xmas_snowman.cpp -- the game code of QuakeC's ad/ad_mon_xmas_snowman.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_xmas.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_xmas_snowman.h"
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
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_snowm_stand1 = 18244;
constexpr int ad_snowm_stand2 = 18245;
constexpr int ad_snowm_stand3 = 18246;
constexpr int ad_snowm_stand4 = 18247;
constexpr int ad_snowm_stand5 = 18248;
constexpr int ad_snowm_stand6 = 18249;
constexpr int ad_snowm_stand7 = 18250;
constexpr int ad_snowm_stand8 = 18251;
constexpr int ad_snowm_walk1 = 18252;
constexpr int ad_snowm_walk2 = 18253;
constexpr int ad_snowm_walk3 = 18254;
constexpr int ad_snowm_walk4 = 18255;
constexpr int ad_snowm_walk5 = 18256;
constexpr int ad_snowm_walk6 = 18257;
constexpr int ad_snowm_walk7 = 18258;
constexpr int ad_snowm_walk8 = 18259;
constexpr int ad_snowm_run1 = 18260;
constexpr int ad_snowm_run2 = 18261;
constexpr int ad_snowm_run3 = 18262;
constexpr int ad_snowm_run4 = 18263;
constexpr int ad_snowm_run5 = 18264;
constexpr int ad_snowm_run6 = 18265;
constexpr int ad_snowm_run7 = 18266;
constexpr int ad_snowm_run8 = 18267;
constexpr int ad_SnowmMelee = 18268;
constexpr int ad_snowm_claw1 = 18269;
constexpr int ad_snowm_claw2 = 18270;
constexpr int ad_snowm_claw3 = 18271;
constexpr int ad_snowm_claw4 = 18272;
constexpr int ad_snowm_claw5 = 18273;
constexpr int ad_SnowmFireNails = 18274;
constexpr int ad_snowm_nail1 = 18275;
constexpr int ad_snowm_nail2 = 18276;
constexpr int ad_snowm_nail3 = 18277;
constexpr int ad_snowm_nail4 = 18278;
constexpr int ad_snowm_nail5 = 18279;
constexpr int ad_snowm_pain1 = 18280;
constexpr int ad_snowm_pain2 = 18281;
constexpr int ad_snowm_pain3 = 18282;
constexpr int ad_snowm_pain4 = 18283;
constexpr int ad_snowm_pain = 18284;
constexpr int ad_snowm_explode = 18285;
constexpr int ad_snowm_die = 18286;
constexpr int ad_monster_xmas_snowman = 18287;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_xmas_snowman.qc:22
void ad_snowm_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_stand1, 2);
	// void() ad_snowm_stand1 = [ $stand1, ad_snowm_stand2 ] {ad_monster_idle_sound();ad_ai_stand();}
	QCPP_STATE(0.0f, G->ad_snowm_stand2);
	QCPP_CALL(592743, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(592744, 0, qct::ad_ai_stand);
}

// ad/ad_mon_xmas_snowman.qc:23
void ad_snowm_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_stand2, 2);
	// void() ad_snowm_stand2 = [ $stand1, ad_snowm_stand3 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_snowm_stand3);
	QCPP_CALL(592747, 0, qct::ad_ai_stand);
}

// ad/ad_mon_xmas_snowman.qc:24
void ad_snowm_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_stand3, 2);
	// void() ad_snowm_stand3 = [ $stand1, ad_snowm_stand4 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_snowm_stand4);
	QCPP_CALL(592750, 0, qct::ad_ai_stand);
}

// ad/ad_mon_xmas_snowman.qc:25
void ad_snowm_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_stand4, 2);
	// void() ad_snowm_stand4 = [ $stand1, ad_snowm_stand5 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_snowm_stand5);
	QCPP_CALL(592753, 0, qct::ad_ai_stand);
}

// ad/ad_mon_xmas_snowman.qc:26
void ad_snowm_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_stand5, 2);
	// void() ad_snowm_stand5 = [ $stand1, ad_snowm_stand6 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_snowm_stand6);
	QCPP_CALL(592756, 0, qct::ad_ai_stand);
}

// ad/ad_mon_xmas_snowman.qc:27
void ad_snowm_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_stand6, 2);
	// void() ad_snowm_stand6 = [ $stand1, ad_snowm_stand7 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_snowm_stand7);
	QCPP_CALL(592759, 0, qct::ad_ai_stand);
}

// ad/ad_mon_xmas_snowman.qc:28
void ad_snowm_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_stand7, 2);
	// void() ad_snowm_stand7 = [ $stand1, ad_snowm_stand8 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_snowm_stand8);
	QCPP_CALL(592762, 0, qct::ad_ai_stand);
}

// ad/ad_mon_xmas_snowman.qc:29
void ad_snowm_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_stand8, 2);
	// void() ad_snowm_stand8 = [ $stand1, ad_snowm_stand1 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_snowm_stand1);
	QCPP_CALL(592765, 0, qct::ad_ai_stand);
}

// ad/ad_mon_xmas_snowman.qc:32
void ad_snowm_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_walk1, 2);
	// void() ad_snowm_walk1 = [ $stand1, ad_snowm_walk2 ] {ad_monster_idle_sound();ad_ai_walk(0);}
	QCPP_STATE(0.0f, G->ad_snowm_walk2);
	QCPP_CALL(592768, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592770, 1, qct::ad_ai_walk);
}

// ad/ad_mon_xmas_snowman.qc:33
void ad_snowm_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_walk2, 3);
	// void() ad_snowm_walk2 = [ $stand1, ad_snowm_walk3 ] {ad_ai_walk(0);};
	QCPP_STATE(0.0f, G->ad_snowm_walk3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592774, 1, qct::ad_ai_walk);
}

// ad/ad_mon_xmas_snowman.qc:34
void ad_snowm_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_walk3, 3);
	// void() ad_snowm_walk3 = [ $stand1, ad_snowm_walk4 ] {ad_ai_walk(0);};
	QCPP_STATE(0.0f, G->ad_snowm_walk4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592778, 1, qct::ad_ai_walk);
}

// ad/ad_mon_xmas_snowman.qc:35
void ad_snowm_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_walk4, 3);
	// void() ad_snowm_walk4 = [ $stand1, ad_snowm_walk5 ] {ad_ai_walk(0);};
	QCPP_STATE(0.0f, G->ad_snowm_walk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592782, 1, qct::ad_ai_walk);
}

// ad/ad_mon_xmas_snowman.qc:36
void ad_snowm_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_walk5, 3);
	// void() ad_snowm_walk5 = [ $stand1, ad_snowm_walk6 ] {ad_ai_walk(0);};
	QCPP_STATE(0.0f, G->ad_snowm_walk6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592786, 1, qct::ad_ai_walk);
}

// ad/ad_mon_xmas_snowman.qc:37
void ad_snowm_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_walk6, 3);
	// void() ad_snowm_walk6 = [ $stand1, ad_snowm_walk7 ] {ad_ai_walk(0);};
	QCPP_STATE(0.0f, G->ad_snowm_walk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592790, 1, qct::ad_ai_walk);
}

// ad/ad_mon_xmas_snowman.qc:38
void ad_snowm_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_walk7, 3);
	// void() ad_snowm_walk7 = [ $stand1, ad_snowm_walk8 ] {ad_ai_walk(0);};
	QCPP_STATE(0.0f, G->ad_snowm_walk8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592794, 1, qct::ad_ai_walk);
}

// ad/ad_mon_xmas_snowman.qc:39
void ad_snowm_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_walk8, 3);
	// void() ad_snowm_walk8 = [ $stand1, ad_snowm_walk1 ] {ad_ai_walk(0);};
	QCPP_STATE(0.0f, G->ad_snowm_walk1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592798, 1, qct::ad_ai_walk);
}

// ad/ad_mon_xmas_snowman.qc:42
void ad_snowm_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_run1, 2);
	// void() ad_snowm_run1 = [ $stand1, ad_snowm_run2 ] {ad_monster_idle_sound();ad_ai_run(0);}
	QCPP_STATE(0.0f, G->ad_snowm_run2);
	QCPP_CALL(592801, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592803, 1, qct::ad_ai_run);
}

// ad/ad_mon_xmas_snowman.qc:43
void ad_snowm_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_run2, 3);
	// void() ad_snowm_run2 = [ $stand1, ad_snowm_run3 ] {ad_ai_run(0);};
	QCPP_STATE(0.0f, G->ad_snowm_run3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592807, 1, qct::ad_ai_run);
}

// ad/ad_mon_xmas_snowman.qc:44
void ad_snowm_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_run3, 3);
	// void() ad_snowm_run3 = [ $stand1, ad_snowm_run4 ] {ad_ai_run(0);};
	QCPP_STATE(0.0f, G->ad_snowm_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592811, 1, qct::ad_ai_run);
}

// ad/ad_mon_xmas_snowman.qc:45
void ad_snowm_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_run4, 3);
	// void() ad_snowm_run4 = [ $stand1, ad_snowm_run5 ] {ad_ai_run(0);};
	QCPP_STATE(0.0f, G->ad_snowm_run5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592815, 1, qct::ad_ai_run);
}

// ad/ad_mon_xmas_snowman.qc:46
void ad_snowm_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_run5, 3);
	// void() ad_snowm_run5 = [ $stand1, ad_snowm_run6 ] {ad_ai_run(0);};
	QCPP_STATE(0.0f, G->ad_snowm_run6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592819, 1, qct::ad_ai_run);
}

// ad/ad_mon_xmas_snowman.qc:47
void ad_snowm_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_run6, 3);
	// void() ad_snowm_run6 = [ $stand1, ad_snowm_run7 ] {ad_ai_run(0);};
	QCPP_STATE(0.0f, G->ad_snowm_run7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592823, 1, qct::ad_ai_run);
}

// ad/ad_mon_xmas_snowman.qc:48
void ad_snowm_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_run7, 3);
	// void() ad_snowm_run7 = [ $stand1, ad_snowm_run8 ] {ad_ai_run(0);};
	QCPP_STATE(0.0f, G->ad_snowm_run8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592827, 1, qct::ad_ai_run);
}

// ad/ad_mon_xmas_snowman.qc:49
void ad_snowm_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_run8, 3);
	// void() ad_snowm_run8 = [ $stand1, ad_snowm_run1 ] {ad_ai_run(0);};
	QCPP_STATE(0.0f, G->ad_snowm_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(592831, 1, qct::ad_ai_run);
}

// ad/ad_mon_xmas_snowman.qc:55
void ad_SnowmMelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SnowmMelee, 2);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_damagebreakable(10);       // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESNOWMAN,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(592848, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		return;
	}
	// sound(self, ad_CHAN_WEAPON, "xmas/snowman/claw.wav", ad_TRUE, ad_TRUE);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69738, "xmas/snowman/claw.wav"), G->TRUE_, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 5;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 5.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_xmas_snowman.qc:79
void ad_snowm_claw1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_claw1, 2);
	// void() ad_snowm_claw1 = [ $claw1, ad_snowm_claw2 ] {ad_ai_face();};
	QCPP_STATE(1.0f, G->ad_snowm_claw2);
	QCPP_CALL(592885, 0, qct::ad_ai_face);
}

// ad/ad_mon_xmas_snowman.qc:80
void ad_snowm_claw2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_claw2, 2);
	// void() ad_snowm_claw2 = [ $claw2, ad_snowm_claw3 ] {ad_ai_face();};
	QCPP_STATE(2.0f, G->ad_snowm_claw3);
	QCPP_CALL(592888, 0, qct::ad_ai_face);
}

// ad/ad_mon_xmas_snowman.qc:81
void ad_snowm_claw3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_claw3, 2);
	// void() ad_snowm_claw3 = [ $claw3, ad_snowm_claw4 ] {ad_ai_face();ad_SnowmMelee();};
	QCPP_STATE(3.0f, G->ad_snowm_claw4);
	QCPP_CALL(592891, 0, qct::ad_ai_face);
	QCPP_CALL(592892, 0, qct::ad_SnowmMelee);
}

// ad/ad_mon_xmas_snowman.qc:82
void ad_snowm_claw4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_claw4, 2);
	// void() ad_snowm_claw4 = [ $claw4, ad_snowm_claw5 ] {};
	QCPP_STATE(4.0f, G->ad_snowm_claw5);
}

// ad/ad_mon_xmas_snowman.qc:83
void ad_snowm_claw5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_claw5, 4);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_snowm_claw5 = [ $claw5, ad_snowm_run1 ] {
	QCPP_STATE(5.0f, G->ad_snowm_run1);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESNOWMAN,ad_FALSE) && self.enemy.health > 0) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.health > 0) self.think = ad_snowm_claw1;
		if (self->health > 0.0f)
		{
			self.set (&qfields::think, G->ad_snowm_claw1);
		}
		// };
	}
}

// ad/ad_mon_xmas_snowman.qc:94
void ad_SnowmFireNails ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SnowmFireNails, 3);
	const Ent self = game::self ();
	float ad_loopvar, t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_loopvar = 0;
	ad_loopvar = 0.0f;
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_NAILSNOWMPROJ + (ad_skill * ad_SPEED_NAILSNOWMSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// sound(self, ad_CHAN_WEAPON, "xmas/snowman/nail_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69739, "xmas/snowman/nail_fire.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// while (ad_loopvar < self.ad_attack_count) {
	for (;;)
	{
		frame.loop (3);
		if (!(ad_loopvar < self->ad_attack_count)) break;
		// ad_vec = (ad_crandom()*20)*v_right + (ad_crandom()*20)*v_up;
		t0 = qc::ad_crandom() * 20.0f;
		v0 = t0 * G->v_right;
		t0 = qc::ad_crandom() * 20.0f;
		ad_vec = v0 + (t0 * G->v_up);
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize((E(self->enemy)->origin + ad_vec) - ad_org);
		// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MONNG, self.ad_attack_speed);
		qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_MONNG, self->ad_attack_speed);
		// ad_loopvar = ad_loopvar + 1;
		ad_loopvar = ad_loopvar + 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_xmas_snowman.qc:123
void ad_snowm_nail1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_nail1, 2);
	// void() ad_snowm_nail1 = [ $attack1, ad_snowm_nail2 ] {ad_ai_face();};
	QCPP_STATE(6.0f, G->ad_snowm_nail2);
	QCPP_CALL(592964, 0, qct::ad_ai_face);
}

// ad/ad_mon_xmas_snowman.qc:124
void ad_snowm_nail2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_nail2, 2);
	// void() ad_snowm_nail2 = [ $attack2, ad_snowm_nail3 ] {ad_ai_face();};
	QCPP_STATE(7.0f, G->ad_snowm_nail3);
	QCPP_CALL(592967, 0, qct::ad_ai_face);
}

// ad/ad_mon_xmas_snowman.qc:125
void ad_snowm_nail3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_nail3, 2);
	// void() ad_snowm_nail3 = [ $attack3, ad_snowm_nail4 ] {ad_ai_face();ad_SnowmFireNails();};
	QCPP_STATE(8.0f, G->ad_snowm_nail4);
	QCPP_CALL(592970, 0, qct::ad_ai_face);
	QCPP_CALL(592971, 0, qct::ad_SnowmFireNails);
}

// ad/ad_mon_xmas_snowman.qc:126
void ad_snowm_nail4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_nail4, 2);
	// void() ad_snowm_nail4 = [ $attack2, ad_snowm_nail5 ] {};
	QCPP_STATE(7.0f, G->ad_snowm_nail5);
}

// ad/ad_mon_xmas_snowman.qc:127
void ad_snowm_nail5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_nail5, 2);
	// void() ad_snowm_nail5 = [ $attack1, ad_snowm_run1 ] {ad_ai_face();};
	QCPP_STATE(6.0f, G->ad_snowm_run1);
	QCPP_CALL(592976, 0, qct::ad_ai_face);
}

// ad/ad_mon_xmas_snowman.qc:132
void ad_snowm_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_pain1, 2);
	// void() ad_snowm_pain1 = [ $claw4, ad_snowm_pain2 ] {};
	QCPP_STATE(4.0f, G->ad_snowm_pain2);
}

// ad/ad_mon_xmas_snowman.qc:133
void ad_snowm_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_pain2, 2);
	// void() ad_snowm_pain2 = [ $claw3, ad_snowm_pain3 ] {};
	QCPP_STATE(3.0f, G->ad_snowm_pain3);
}

// ad/ad_mon_xmas_snowman.qc:134
void ad_snowm_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_pain3, 2);
	// void() ad_snowm_pain3 = [ $claw2, ad_snowm_pain4 ] {};
	QCPP_STATE(2.0f, G->ad_snowm_pain4);
}

// ad/ad_mon_xmas_snowman.qc:135
void ad_snowm_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_pain4, 2);
	// void() ad_snowm_pain4 = [ $claw1, ad_snowm_run1 ] {};
	QCPP_STATE(1.0f, G->ad_snowm_run1);
}

// ad/ad_mon_xmas_snowman.qc:139
void ad_snowm_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_pain, 3);
	const Ent self = game::self ();
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) ad_snowm_pain1 ();
		}
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_snowm_pain1();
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
			// ad_snowm_pain1 ();
			qc::ad_snowm_pain1();
		}
		// };
	}
}

// ad/ad_mon_xmas_snowman.qc:161
void ad_snowm_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_explode, 2);
	int t0;
	// ad_entity_hide (self);
	qc::ad_entity_hide(G->self.ofs ());
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// if (self.ad_death_dmg > 0)
	if (E(G->self)->ad_death_dmg > 0.0f)
	{
		// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(G->self.ofs (), G->self.ofs (), E(G->self)->ad_death_dmg, G->world.ofs (), G->FL_CLIENT_);
	}
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound);
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QI(E(G->self)->ad_death_sound.bits ()));
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_ThrowGib(25, 1);
	qc::ad_ThrowGib(25.0f, 1.0f);
	// ad_ThrowGib(11, 1);
	qc::ad_ThrowGib(11.0f, 1.0f);
	// ad_ThrowGib(12, 1);
	qc::ad_ThrowGib(12.0f, 1.0f);
	// ad_ThrowGib(13, 8 + rint(random()*8));
	t0 = QI(8.0f + qbi::rint(qbi::random() * 8.0f));
	qc::ad_ThrowGib(13.0f, QF(t0));
	// };
}

// ad/ad_mon_xmas_snowman.qc:203
void ad_snowm_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_die, 1);
	bool t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		// sound (self, ad_CHAN_BODY, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(E(G->self)->ad_death_sound.bits ()), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_BODY, self.ad_death_sound2, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(E(G->self)->ad_death_sound2.bits ()), 1.0f, G->TRUE_);
		// ad_snowm_explode();
	}
	qc::ad_snowm_explode();
	// };
}

// ad/ad_mon_xmas_snowman.qc:218
void ad_monster_xmas_snowman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_xmas_snowman, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/xmas/mon_snowman.mdl";  // Top Hat Snow
	self.set (&qfields::mdl, game::Str (QSTR(69740, "progs/xmas/mon_snowman.mdl")));
	// self.ad_headmdl = "progs/xmas/h_snowman.mdl";  // Top Hat
	self.set (&qfields::ad_headmdl, game::Str (QSTR(69741, "progs/xmas/h_snowman.mdl")));
	// self.ad_gib1mdl = "progs/xmas/gib_snowclaw.mdl"; // Claw
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69742, "progs/xmas/gib_snowclaw.mdl")));
	// self.ad_gib2mdl = "progs/xmas/gib_snowgun.mdl"; // Nail Gun
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(69743, "progs/xmas/gib_snowgun.mdl")));
	// self.ad_gib3mdl = "progs/xmas/gib_snowball.mdl"; // Snowballs
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(69744, "progs/xmas/gib_snowball.mdl")));
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// self.ad_gib2sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib2sound, G->IID_ANTIGRAV_);
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);    // Top Hat
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (self.ad_gib1mdl);    // Claw
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);    // Gun
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);    // Snow-BALLS!
	QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
	// precache_model (ad_MODEL_PROJ_NGRED);   // Red Nails (easier to see)
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NGRED);
	// self.ad_idle_sound = "xmas/snowman/idle.wav"; // Rustling sound
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69745, "xmas/snowman/idle.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// self.ad_sight_sound = "xmas/snowman/sight1.wav"; // Deep voice
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69746, "xmas/snowman/sight1.wav")));
	// self.ad_sight_sound2 = "xmas/snowman/sight2.wav"; // Growling
	self.set (&qfields::ad_sight_sound2, game::Str (QSTR(69747, "xmas/snowman/sight2.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// precache_sound (self.ad_sight_sound2);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound2.bits ());
	// self.ad_sight_count = 2;
	self.set (&qfields::ad_sight_count, 2.0f);
	// precache_sound ("xmas/snowman/claw.wav");
	QBUILTIN(qb::precache_sound, QSTR(69738, "xmas/snowman/claw.wav"));
	// precache_sound ("xmas/snowman/nail_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69739, "xmas/snowman/nail_fire.wav"));
	// self.ad_pain_sound = "xmas/snowman/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69748, "xmas/snowman/pain1.wav")));
	// self.ad_pain_sound2 = "xmas/snowman/pain2.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(69749, "xmas/snowman/pain2.wav")));
	// self.ad_death_sound = "xmas/snowman/death1.wav";
	self.set (&qfields::ad_death_sound, game::Str (QSTR(69750, "xmas/snowman/death1.wav")));
	// self.ad_death_sound2 = "xmas/snowman/death2.wav";
	self.set (&qfields::ad_death_sound2, game::Str (QSTR(69751, "xmas/snowman/death2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// precache_sound (self.ad_death_sound2);
	QBUILTIN(qb::precache_sound, self->ad_death_sound2.bits ());
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 125;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 125.0f);
	}
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_SNOWMAN;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, G->IID_ANTIGRAV_);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;    // Still in one peice
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Light pain threshold
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small sounding feet
	self.set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Not Supported
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_meleeoffset = '24 0 20';  // Claw attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3(24.0f, 0.0f, 20.0f));
	// self.ad_attack_offset = '24 0 20';  // Run + Gun vector
	self.set (&qfields::ad_attack_offset, glm::vec3(24.0f, 0.0f, 20.0f));
	// self.ad_bleedcolour = ad_MON_BCOLOR_SILVER;// Red is odd for snow
	self.set (&qfields::ad_bleedcolour, G->IID_LAVA_NAILS_);
	// self.ad_deathstring = " was smashed on a Snowman\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69752, " was smashed on a Snowman\n")));
	// if (self.ad_attack_count < 1) self.ad_attack_count = 5;
	if (self->ad_attack_count < 1.0f)
	{
		self.set (&qfields::ad_attack_count, 5.0f);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_SnowmanCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_SnowmanCheckAttack);
	// self.ad_th_stand = ad_snowm_stand1;
	self.set (&qfields::ad_th_stand, G->ad_snowm_stand1);
	// self.ad_th_walk = ad_snowm_walk1;
	self.set (&qfields::ad_th_walk, G->ad_snowm_walk1);
	// self.ad_th_run = ad_snowm_run1;
	self.set (&qfields::ad_th_run, G->ad_snowm_run1);
	// self.ad_th_melee = ad_snowm_claw1;
	self.set (&qfields::ad_th_melee, G->ad_snowm_claw1);
	// self.ad_th_missile = ad_snowm_nail1;
	self.set (&qfields::ad_th_missile, G->ad_snowm_nail1);
	// self.ad_th_pain = ad_snowm_pain;
	self.set (&qfields::ad_th_pain, G->ad_snowm_pain);
	// self.ad_th_die = ad_snowm_die;
	self.set (&qfields::ad_th_die, G->ad_snowm_die);
	// self.ad_classtype = ad_CT_MONSNOWMAN;
	self.set (&qfields::ad_classtype, G->ad_CT_MONSNOWMAN);
	// self.ad_classgroup = ad_CG_XMAS;
	self.set (&qfields::ad_classgroup, G->ad_CG_XMAS);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_snowm_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_stand1 ();
	QCPP_DONEG();
}
void ad_snowm_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_stand2 ();
	QCPP_DONEG();
}
void ad_snowm_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_stand3 ();
	QCPP_DONEG();
}
void ad_snowm_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_stand4 ();
	QCPP_DONEG();
}
void ad_snowm_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_stand5 ();
	QCPP_DONEG();
}
void ad_snowm_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_stand6 ();
	QCPP_DONEG();
}
void ad_snowm_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_stand7 ();
	QCPP_DONEG();
}
void ad_snowm_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_stand8 ();
	QCPP_DONEG();
}
void ad_snowm_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_walk1 ();
	QCPP_DONEG();
}
void ad_snowm_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_walk2 ();
	QCPP_DONEG();
}
void ad_snowm_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_walk3 ();
	QCPP_DONEG();
}
void ad_snowm_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_walk4 ();
	QCPP_DONEG();
}
void ad_snowm_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_walk5 ();
	QCPP_DONEG();
}
void ad_snowm_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_walk6 ();
	QCPP_DONEG();
}
void ad_snowm_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_walk7 ();
	QCPP_DONEG();
}
void ad_snowm_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_walk8 ();
	QCPP_DONEG();
}
void ad_snowm_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_run1 ();
	QCPP_DONEG();
}
void ad_snowm_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_run2 ();
	QCPP_DONEG();
}
void ad_snowm_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_run3 ();
	QCPP_DONEG();
}
void ad_snowm_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_run4 ();
	QCPP_DONEG();
}
void ad_snowm_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_run5 ();
	QCPP_DONEG();
}
void ad_snowm_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_run6 ();
	QCPP_DONEG();
}
void ad_snowm_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_run7 ();
	QCPP_DONEG();
}
void ad_snowm_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_run8 ();
	QCPP_DONEG();
}
void ad_SnowmMelee ()
{
	float *const qg = qcvm->globals;
	qc::ad_SnowmMelee ();
	QCPP_DONEG();
}
void ad_snowm_claw1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_claw1 ();
	QCPP_DONEG();
}
void ad_snowm_claw2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_claw2 ();
	QCPP_DONEG();
}
void ad_snowm_claw3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_claw3 ();
	QCPP_DONEG();
}
void ad_snowm_claw4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_claw4 ();
	QCPP_DONEG();
}
void ad_snowm_claw5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_claw5 ();
	QCPP_DONEG();
}
void ad_SnowmFireNails ()
{
	float *const qg = qcvm->globals;
	qc::ad_SnowmFireNails ();
	QCPP_DONEG();
}
void ad_snowm_nail1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_nail1 ();
	QCPP_DONEG();
}
void ad_snowm_nail2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_nail2 ();
	QCPP_DONEG();
}
void ad_snowm_nail3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_nail3 ();
	QCPP_DONEG();
}
void ad_snowm_nail4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_nail4 ();
	QCPP_DONEG();
}
void ad_snowm_nail5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_nail5 ();
	QCPP_DONEG();
}
void ad_snowm_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_pain1 ();
	QCPP_DONEG();
}
void ad_snowm_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_pain2 ();
	QCPP_DONEG();
}
void ad_snowm_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_pain3 ();
	QCPP_DONEG();
}
void ad_snowm_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_pain4 ();
	QCPP_DONEG();
}
void ad_snowm_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_snowm_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_explode ();
	QCPP_DONEG();
}
void ad_snowm_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_snowm_die ();
	QCPP_DONEG();
}
void ad_monster_xmas_snowman ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_xmas_snowman ();
	QCPP_DONEG();
}
} // namespace qct
