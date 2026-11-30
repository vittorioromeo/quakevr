// ad_mon_demon.cpp -- the game code of QuakeC's ad/ad_mon_demon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_demon.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_demon1_stand1 = 11460;
constexpr int ad_demon1_stand2 = 11461;
constexpr int ad_demon1_stand3 = 11462;
constexpr int ad_demon1_stand4 = 11463;
constexpr int ad_demon1_stand5 = 11464;
constexpr int ad_demon1_stand6 = 11465;
constexpr int ad_demon1_stand7 = 11466;
constexpr int ad_demon1_stand8 = 11467;
constexpr int ad_demon1_stand9 = 11468;
constexpr int ad_demon1_stand10 = 11469;
constexpr int ad_demon1_stand11 = 11470;
constexpr int ad_demon1_stand12 = 11471;
constexpr int ad_demon1_stand13 = 11472;
constexpr int ad_demon1_walk1 = 11473;
constexpr int ad_demon1_walk2 = 11474;
constexpr int ad_demon1_walk3 = 11475;
constexpr int ad_demon1_walk4 = 11476;
constexpr int ad_demon1_walk5 = 11477;
constexpr int ad_demon1_walk6 = 11478;
constexpr int ad_demon1_walk7 = 11479;
constexpr int ad_demon1_walk8 = 11480;
constexpr int ad_demon1_run1 = 11481;
constexpr int ad_demon1_run2 = 11482;
constexpr int ad_demon1_run3 = 11483;
constexpr int ad_demon1_run4 = 11484;
constexpr int ad_demon1_run5 = 11485;
constexpr int ad_demon1_run6 = 11486;
constexpr int ad_Demon_Claw = 11487;
constexpr int ad_demon1_atta1 = 11488;
constexpr int ad_demon1_atta2 = 11489;
constexpr int ad_demon1_atta3 = 11490;
constexpr int ad_demon1_atta4 = 11491;
constexpr int ad_demon1_atta5 = 11492;
constexpr int ad_demon1_atta6 = 11493;
constexpr int ad_demon1_atta7 = 11494;
constexpr int ad_demon1_atta8 = 11495;
constexpr int ad_demon1_atta9 = 11496;
constexpr int ad_demon1_atta10 = 11497;
constexpr int ad_demon1_atta11 = 11498;
constexpr int ad_demon1_atta12 = 11499;
constexpr int ad_demon1_atta13 = 11500;
constexpr int ad_demon1_atta14 = 11501;
constexpr int ad_demon1_atta15 = 11502;
constexpr int ad_Demon_JumpTouch = 11503;
constexpr int ad_demon1_jump1 = 11504;
constexpr int ad_demon1_jump2 = 11505;
constexpr int ad_demon1_jump3 = 11506;
constexpr int ad_demon1_jump4 = 11507;
constexpr int ad_demon1_jump5 = 11508;
constexpr int ad_demon1_jump6 = 11509;
constexpr int ad_demon1_jump7 = 11510;
constexpr int ad_demon1_jump8 = 11511;
constexpr int ad_demon1_jump9 = 11512;
constexpr int ad_demon1_jump10 = 11513;
constexpr int ad_demon1_jump11 = 11514;
constexpr int ad_demon1_jump12 = 11515;
constexpr int ad_demon1_pain1 = 11516;
constexpr int ad_demon1_pain2 = 11517;
constexpr int ad_demon1_pain3 = 11518;
constexpr int ad_demon1_pain4 = 11519;
constexpr int ad_demon1_pain5 = 11520;
constexpr int ad_demon1_pain6 = 11521;
constexpr int ad_demon1_pain = 11522;
constexpr int ad_demon1_death1 = 11523;
constexpr int ad_demon1_death2 = 11524;
constexpr int ad_demon1_death3 = 11525;
constexpr int ad_demon1_death4 = 11526;
constexpr int ad_demon1_death5 = 11527;
constexpr int ad_demon1_death6 = 11528;
constexpr int ad_demon1_death7 = 11529;
constexpr int ad_demon1_death8 = 11530;
constexpr int ad_demon1_death9 = 11531;
constexpr int ad_demon1_die = 11532;
constexpr int ad_monster_demon1 = 11533;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_demon.qc:32
void ad_demon1_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand1, 2);
	// void() ad_demon1_stand1 =[ $stand1, ad_demon1_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_demon1_stand2);
	QCPP_CALL(537470, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(537471, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:33
void ad_demon1_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand2, 2);
	// void() ad_demon1_stand2 =[ $stand2, ad_demon1_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_demon1_stand3);
	QCPP_CALL(537474, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:34
void ad_demon1_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand3, 2);
	// void() ad_demon1_stand3 =[ $stand3, ad_demon1_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_demon1_stand4);
	QCPP_CALL(537477, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:35
void ad_demon1_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand4, 2);
	// void() ad_demon1_stand4 =[ $stand4, ad_demon1_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_demon1_stand5);
	QCPP_CALL(537480, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:36
void ad_demon1_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand5, 2);
	// void() ad_demon1_stand5 =[ $stand5, ad_demon1_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_demon1_stand6);
	QCPP_CALL(537483, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:37
void ad_demon1_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand6, 2);
	// void() ad_demon1_stand6 =[ $stand6, ad_demon1_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_demon1_stand7);
	QCPP_CALL(537486, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:38
void ad_demon1_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand7, 2);
	// void() ad_demon1_stand7 =[ $stand7, ad_demon1_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_demon1_stand8);
	QCPP_CALL(537489, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:39
void ad_demon1_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand8, 2);
	// void() ad_demon1_stand8 =[ $stand8, ad_demon1_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_demon1_stand9);
	QCPP_CALL(537492, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:40
void ad_demon1_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand9, 2);
	// void() ad_demon1_stand9 =[ $stand9, ad_demon1_stand10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_demon1_stand10);
	QCPP_CALL(537495, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:41
void ad_demon1_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand10, 2);
	// void() ad_demon1_stand10 =[ $stand10, ad_demon1_stand11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_demon1_stand11);
	QCPP_CALL(537498, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:42
void ad_demon1_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand11, 2);
	// void() ad_demon1_stand11 =[ $stand11, ad_demon1_stand12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_demon1_stand12);
	QCPP_CALL(537501, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:43
void ad_demon1_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand12, 2);
	// void() ad_demon1_stand12 =[ $stand12, ad_demon1_stand13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_demon1_stand13);
	QCPP_CALL(537504, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:44
void ad_demon1_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_stand13, 2);
	// void() ad_demon1_stand13 =[ $stand13, ad_demon1_stand1 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_demon1_stand1);
	QCPP_CALL(537507, 0, qct::ad_ai_stand);
}

// ad/ad_mon_demon.qc:47
void ad_demon1_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_walk1, 3);
	// void() ad_demon1_walk1 =[ $walk1,  ad_demon1_walk2 ] {
	QCPP_STATE(13.0f, G->ad_demon1_walk2);
	// ad_monster_footstep(ad_FALSE); ad_monster_idle_sound(); ad_ai_walk(8);};
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(537511, 1, qct::ad_monster_footstep);
	QCPP_CALL(537512, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(537514, 1, qct::ad_ai_walk);
}

// ad/ad_mon_demon.qc:49
void ad_demon1_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_walk2, 3);
	// void() ad_demon1_walk2 =[ $walk2,  ad_demon1_walk3 ] {ad_ai_walk(6);};
	QCPP_STATE(14.0f, G->ad_demon1_walk3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(537518, 1, qct::ad_ai_walk);
}

// ad/ad_mon_demon.qc:50
void ad_demon1_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_walk3, 3);
	// void() ad_demon1_walk3 =[ $walk3,  ad_demon1_walk4 ] {ad_ai_walk(6);};
	QCPP_STATE(15.0f, G->ad_demon1_walk4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(537522, 1, qct::ad_ai_walk);
}

// ad/ad_mon_demon.qc:51
void ad_demon1_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_walk4, 3);
	// void() ad_demon1_walk4 =[ $walk4,  ad_demon1_walk5 ] {ad_ai_walk(7);};
	QCPP_STATE(16.0f, G->ad_demon1_walk5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(537526, 1, qct::ad_ai_walk);
}

// ad/ad_mon_demon.qc:52
void ad_demon1_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_walk5, 3);
	// void() ad_demon1_walk5 =[ $walk5,  ad_demon1_walk6 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_demon1_walk6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(537530, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(537532, 1, qct::ad_ai_walk);
}

// ad/ad_mon_demon.qc:53
void ad_demon1_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_walk6, 3);
	// void() ad_demon1_walk6 =[ $walk6,  ad_demon1_walk7 ] {ad_ai_walk(6);};
	QCPP_STATE(18.0f, G->ad_demon1_walk7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(537536, 1, qct::ad_ai_walk);
}

// ad/ad_mon_demon.qc:54
void ad_demon1_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_walk7, 3);
	// void() ad_demon1_walk7 =[ $walk7,  ad_demon1_walk8 ] {ad_ai_walk(10);};
	QCPP_STATE(19.0f, G->ad_demon1_walk8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(537540, 1, qct::ad_ai_walk);
}

// ad/ad_mon_demon.qc:55
void ad_demon1_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_walk8, 3);
	// void() ad_demon1_walk8 =[ $walk8,  ad_demon1_walk1 ] {ad_ai_walk(10);};
	QCPP_STATE(20.0f, G->ad_demon1_walk1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(537544, 1, qct::ad_ai_walk);
}

// ad/ad_mon_demon.qc:58
void ad_demon1_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_run1, 2);
	// void() ad_demon1_run1 =[ $run1,  ad_demon1_run2 ] {ad_monster_idle_sound(); ad_ai_run(20);};
	QCPP_STATE(21.0f, G->ad_demon1_run2);
	QCPP_CALL(537547, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(537549, 1, qct::ad_ai_run);
}

// ad/ad_mon_demon.qc:59
void ad_demon1_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_run2, 3);
	// void() ad_demon1_run2 =[ $run2,  ad_demon1_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(15);};
	QCPP_STATE(22.0f, G->ad_demon1_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(537553, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(537555, 1, qct::ad_ai_run);
}

// ad/ad_mon_demon.qc:60
void ad_demon1_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_run3, 3);
	// void() ad_demon1_run3 =[ $run3,  ad_demon1_run4 ] {ad_ai_run(36);};
	QCPP_STATE(23.0f, G->ad_demon1_run4);
	F(OFS_PARM0) = 36.0f;
	QCPP_CALL(537559, 1, qct::ad_ai_run);
}

// ad/ad_mon_demon.qc:61
void ad_demon1_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_run4, 3);
	// void() ad_demon1_run4 =[ $run4,  ad_demon1_run5 ] {ad_ai_run(20);};
	QCPP_STATE(24.0f, G->ad_demon1_run5);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(537563, 1, qct::ad_ai_run);
}

// ad/ad_mon_demon.qc:62
void ad_demon1_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_run5, 3);
	// void() ad_demon1_run5 =[ $run5,  ad_demon1_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(15);};
	QCPP_STATE(25.0f, G->ad_demon1_run6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(537567, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(537569, 1, qct::ad_ai_run);
}

// ad/ad_mon_demon.qc:63
void ad_demon1_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_run6, 3);
	// void() ad_demon1_run6 =[ $run6,  ad_demon1_run1 ] {ad_ai_run(36);};
	QCPP_STATE(26.0f, G->ad_demon1_run1);
	F(OFS_PARM0) = 36.0f;
	QCPP_CALL(537573, 1, qct::ad_ai_run);
}

// ad/ad_mon_demon.qc:74
void ad_Demon_Claw (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Demon_Claw, 2);
	float ad_ldmg;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 ad_before;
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
	// VR_MeleeArc_TurnBegin(); ad_ai_face (); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)      // Turn towards enemy target
	qc::VR_MeleeArc_TurnBegin();
	qc::ad_ai_face();
	qc::VR_MeleeArc_TurnEnd();
	// local vector ad_before = self.origin; // QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_before = E(G->self)->origin;
	// ad_walkmove (self.ideal_yaw, 12);
	qc::ad_walkmove(E(G->self)->ideal_yaw, 12.0f);
	// VR_MeleeSpace_Step(ad_before); // Get extra close to enemy target
	qc::VR_MeleeSpace_Step(ad_before);
	// ad_ai_damagebreakable(20);   // Damage any breakables
	qc::ad_ai_damagebreakable(20.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDEMON,ad_FALSE), ad_FALSE, ad_FALSE) || !self.enemy.takedamage) { // AD support: reach and melee arc (fight.qc 
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(537599, 3, qct::VR_MeleeBlow);
	t0 = QI(!F(OFS_RETURN));
	if (!t0)
	{
		t1 = QI(!E(E(G->self)->enemy)->takedamage);
	}
	if (QF(t0) || QF(t1))
	{
		// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			qc::sound(G->self.ofs (), G->TRUE_, QSTR(68693, "weapons/sword1a.wav"), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
			goto s537648;
		}
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68694, "weapons/sword1b.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
	}
	// sound (self, ad_CHAN_WEAPON, "demon/dhit2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55573, "demon/dhit2.wav"), 1.0f, G->TRUE_);
	// ad_ldmg = 10 + 5*random();
	t0 = QI(5.0f * qbi::random());
	ad_ldmg = 10.0f + QF(t0);
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_side);
	// };
s537648:
}

// ad/ad_mon_demon.qc:106
void ad_demon1_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta1, 3);
	// void() ad_demon1_atta1 =[ $attacka1,  ad_demon1_atta2 ] {ad_ai_charge(4);};
	QCPP_STATE(54.0f, G->ad_demon1_atta2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(537651, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:107
void ad_demon1_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta2, 3);
	// void() ad_demon1_atta2 =[ $attacka2,  ad_demon1_atta3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(0);};
	QCPP_STATE(55.0f, G->ad_demon1_atta3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(537655, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(537657, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:108
void ad_demon1_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta3, 3);
	// void() ad_demon1_atta3 =[ $attacka3,  ad_demon1_atta4 ] {ad_ai_charge(0);};
	QCPP_STATE(56.0f, G->ad_demon1_atta4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(537661, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:109
void ad_demon1_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta4, 3);
	// void() ad_demon1_atta4 =[ $attacka4,  ad_demon1_atta5 ] {ad_ai_charge(1);};
	QCPP_STATE(57.0f, G->ad_demon1_atta5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(537665, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:110
void ad_demon1_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta5, 3);
	// void() ad_demon1_atta5 =[ $attacka5,  ad_demon1_atta6 ] {ad_ai_charge(2); ad_Demon_Claw(150);};
	QCPP_STATE(58.0f, G->ad_demon1_atta6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(537669, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 150.0f;
	QCPP_CALL(537671, 1, qct::ad_Demon_Claw);
}

// ad/ad_mon_demon.qc:111
void ad_demon1_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta6, 3);
	// void() ad_demon1_atta6 =[ $attacka6,  ad_demon1_atta7 ] {ad_ai_charge(1);};
	QCPP_STATE(59.0f, G->ad_demon1_atta7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(537675, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:112
void ad_demon1_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta7, 3);
	// void() ad_demon1_atta7 =[ $attacka7,  ad_demon1_atta8 ] {ad_ai_charge(6);};
	QCPP_STATE(60.0f, G->ad_demon1_atta8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(537679, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:113
void ad_demon1_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta8, 3);
	// void() ad_demon1_atta8 =[ $attacka8,  ad_demon1_atta9 ] {ad_ai_charge(8);};
	QCPP_STATE(61.0f, G->ad_demon1_atta9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(537683, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:114
void ad_demon1_atta9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta9, 3);
	// void() ad_demon1_atta9 =[ $attacka9,  ad_demon1_atta10] {ad_ai_charge(4);};
	QCPP_STATE(62.0f, G->ad_demon1_atta10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(537687, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:115
void ad_demon1_atta10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta10, 3);
	// void() ad_demon1_atta10 =[ $attacka10,  ad_demon1_atta11] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2);};
	QCPP_STATE(63.0f, G->ad_demon1_atta11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(537691, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(537693, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:116
void ad_demon1_atta11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta11, 3);
	// void() ad_demon1_atta11 =[ $attacka11,  ad_demon1_atta12] {ad_Demon_Claw(-150);};
	QCPP_STATE(64.0f, G->ad_demon1_atta12);
	F(OFS_PARM0) = -150.0f;
	QCPP_CALL(537697, 1, qct::ad_Demon_Claw);
}

// ad/ad_mon_demon.qc:117
void ad_demon1_atta12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta12, 3);
	// void() ad_demon1_atta12 =[ $attacka12,  ad_demon1_atta13] {ad_ai_charge(5);};
	QCPP_STATE(65.0f, G->ad_demon1_atta13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(537701, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:118
void ad_demon1_atta13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta13, 3);
	// void() ad_demon1_atta13 =[ $attacka13,  ad_demon1_atta14] {ad_ai_charge(8);};
	QCPP_STATE(66.0f, G->ad_demon1_atta14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(537705, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:119
void ad_demon1_atta14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta14, 3);
	// void() ad_demon1_atta14 =[ $attacka14,  ad_demon1_atta15] {ad_ai_charge(4);};
	QCPP_STATE(67.0f, G->ad_demon1_atta15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(537709, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:120
void ad_demon1_atta15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_atta15, 3);
	// void() ad_demon1_atta15 =[ $attacka15,  ad_demon1_run1] {ad_ai_charge(4);};
	QCPP_STATE(68.0f, G->ad_demon1_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(537713, 1, qct::ad_ai_charge);
}

// ad/ad_mon_demon.qc:128
void ad_Demon_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Demon_JumpTouch, 3);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(50);    // Damage any breakables
	qc::ad_ai_jumpbreakable(50.0f);
	// self.touch = ad_SUB_Null;    // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1;  // Total amount of touch jumps
	game::self ().set (&qfields::count, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit;  // Exit frame
	game::self ().set (&qfields::think, E(G->self)->ad_th_jumpexit);
	// if (self.ad_jumptouch == other) self.jump_flag = time + ad_MONAI_JUMPTIMEOUT;
	if (E(G->self)->ad_jumptouch == G->other)
	{
		game::self ().set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	}
	// self.ad_jumptouch = other;    // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = E(G->self)->ad_classtype != E(G->other)->ad_classtype;
	if (t0 && E(G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 40 + 10*random();
			t0 = 10.0f * qbi::random();
			ad_ldmg = 40.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray(G->self.ofs (), G->other.ofs (), G->cVR_OffHand);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray(G->self.ofs (), G->other.ofs (), G->cVR_OffHand);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray(G->self.ofs (), G->other.ofs (), G->cVR_OffHand);
			// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
			if (E(G->self)->ad_poisonous != 0.0f)
			{
				qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
			}
			// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
		}
	}
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E(G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_demon.qc:170
void ad_demon1_jump1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump1, 2);
	const Ent self = game::self ();
	// void() ad_demon1_jump1 =[ $leap1,  ad_demon1_jump2 ] {ad_ai_face();
	QCPP_STATE(27.0f, G->ad_demon1_jump2);
	qc::ad_ai_face();
	// self.jump_flag = time; // No jump time limits
	self.set (&qfields::jump_flag, G->time);
	// sound (self, ad_CHAN_VOICE, "demon/djump.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55574, "demon/djump.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_demon.qc:174
void ad_demon1_jump2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump2, 2);
	// void() ad_demon1_jump2 =[ $leap2,  ad_demon1_jump3 ] {ad_ai_face();};
	QCPP_STATE(28.0f, G->ad_demon1_jump3);
	QCPP_CALL(537808, 0, qct::ad_ai_face);
}

// ad/ad_mon_demon.qc:175
void ad_demon1_jump3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump3, 2);
	// void() ad_demon1_jump3 =[ $leap3,  ad_demon1_jump4 ] {ad_ai_face();};
	QCPP_STATE(29.0f, G->ad_demon1_jump4);
	QCPP_CALL(537811, 0, qct::ad_ai_face);
}

// ad/ad_mon_demon.qc:176
void ad_demon1_jump4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump4, 2);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v0;
	// void() ad_demon1_jump4 =[ $leap4,  ad_demon1_jump5 ] {
	QCPP_STATE(30.0f, G->ad_demon1_jump5);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time; // No jump time limits
	self.set (&qfields::jump_flag, G->time);
	// self.touch = ad_Demon_JumpTouch;
	self.set (&qfields::touch, G->ad_Demon_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF(t0));
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_demon.qc:187
void ad_demon1_jump5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump5, 2);
	// void() ad_demon1_jump5 =[ $leap5,  ad_demon1_jump6 ] {};
	QCPP_STATE(31.0f, G->ad_demon1_jump6);
}

// ad/ad_mon_demon.qc:188
void ad_demon1_jump6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump6, 2);
	// void() ad_demon1_jump6 =[ $leap6,  ad_demon1_jump7 ] {};
	QCPP_STATE(32.0f, G->ad_demon1_jump7);
}

// ad/ad_mon_demon.qc:189
void ad_demon1_jump7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump7, 2);
	// void() ad_demon1_jump7 =[ $leap7,  ad_demon1_jump8 ] {};
	QCPP_STATE(33.0f, G->ad_demon1_jump8);
}

// ad/ad_mon_demon.qc:190
void ad_demon1_jump8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump8, 2);
	// void() ad_demon1_jump8 =[  $leap8,  ad_demon1_jump9 ] {};
	QCPP_STATE(34.0f, G->ad_demon1_jump9);
}

// ad/ad_mon_demon.qc:191
void ad_demon1_jump9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump9, 2);
	// void() ad_demon1_jump9 =[  $leap9,  ad_demon1_jump10 ] {};
	QCPP_STATE(35.0f, G->ad_demon1_jump10);
}

// ad/ad_mon_demon.qc:192
void ad_demon1_jump10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump10, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_demon1_jump10 =[  $leap10, ad_demon1_jump1 ] {
	QCPP_STATE(36.0f, G->ad_demon1_jump1);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(self->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random() * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_demon1_jump3;
		self.set (&qfields::think, G->ad_demon1_jump3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_demon.qc:201
void ad_demon1_jump11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump11, 3);
	// void() ad_demon1_jump11 =[  $leap11, ad_demon1_jump12] {ad_monster_footstep(ad_FALSE); };
	QCPP_STATE(37.0f, G->ad_demon1_jump12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(537871, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_demon.qc:202
void ad_demon1_jump12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_jump12, 2);
	// void() ad_demon1_jump12 =[  $leap12, ad_demon1_run1 ] {ad_ai_resetangles();};
	QCPP_STATE(38.0f, G->ad_demon1_run1);
	QCPP_CALL(537874, 0, qct::ad_ai_resetangles);
}

// ad/ad_mon_demon.qc:207
void ad_demon1_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_pain1, 2);
	// void() ad_demon1_pain1 =[ $pain1,  ad_demon1_pain2 ] {};
	QCPP_STATE(39.0f, G->ad_demon1_pain2);
}

// ad/ad_mon_demon.qc:208
void ad_demon1_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_pain2, 2);
	// void() ad_demon1_pain2 =[ $pain2,  ad_demon1_pain3 ] {};
	QCPP_STATE(40.0f, G->ad_demon1_pain3);
}

// ad/ad_mon_demon.qc:209
void ad_demon1_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_pain3, 2);
	// void() ad_demon1_pain3 =[ $pain3,  ad_demon1_pain4 ] {};
	QCPP_STATE(41.0f, G->ad_demon1_pain4);
}

// ad/ad_mon_demon.qc:210
void ad_demon1_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_pain4, 2);
	// void() ad_demon1_pain4 =[ $pain4,  ad_demon1_pain5 ] {};
	QCPP_STATE(42.0f, G->ad_demon1_pain5);
}

// ad/ad_mon_demon.qc:211
void ad_demon1_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_pain5, 2);
	// void() ad_demon1_pain5 =[ $pain5,  ad_demon1_pain6 ] {};
	QCPP_STATE(43.0f, G->ad_demon1_pain6);
}

// ad/ad_mon_demon.qc:212
void ad_demon1_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_pain6, 2);
	// void() ad_demon1_pain6 =[ $pain6,  ad_demon1_run1 ] {};
	QCPP_STATE(44.0f, G->ad_demon1_run1);
}

// ad/ad_mon_demon.qc:216
void ad_demon1_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_pain, 3);
	const Ent self = game::self ();
	// if (self.touch == ad_Demon_JumpTouch) return;
	if (self->touch == G->ad_Demon_JumpTouch)
	{
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_demon1_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_demon1_pain1();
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
			// ad_demon1_pain1 ();
			qc::ad_demon1_pain1();
		}
		// };
	}
}

// ad/ad_mon_demon.qc:236
void ad_demon1_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_death1, 2);
	// void() ad_demon1_death1 =[ $death1, ad_demon1_death2 ] {};
	QCPP_STATE(45.0f, G->ad_demon1_death2);
}

// ad/ad_mon_demon.qc:237
void ad_demon1_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_death2, 2);
	// void() ad_demon1_death2 =[ $death2, ad_demon1_death3 ] {ad_monster_check_gib();};
	QCPP_STATE(46.0f, G->ad_demon1_death3);
	QCPP_CALL(537922, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_demon.qc:238
void ad_demon1_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_death3, 2);
	// void() ad_demon1_death3 =[ $death3, ad_demon1_death4 ] {ad_monster_check_gib();
	QCPP_STATE(47.0f, G->ad_demon1_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_demon.qc:240
void ad_demon1_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_death4, 2);
	// void() ad_demon1_death4 =[ $death4, ad_demon1_death5 ] {};
	QCPP_STATE(48.0f, G->ad_demon1_death5);
}

// ad/ad_mon_demon.qc:241
void ad_demon1_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_death5, 2);
	// void() ad_demon1_death5 =[ $death5, ad_demon1_death6 ] {};
	QCPP_STATE(49.0f, G->ad_demon1_death6);
}

// ad/ad_mon_demon.qc:242
void ad_demon1_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_death6, 2);
	// void() ad_demon1_death6 =[ $death6, ad_demon1_death7 ] {};
	QCPP_STATE(50.0f, G->ad_demon1_death7);
}

// ad/ad_mon_demon.qc:243
void ad_demon1_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_death7, 2);
	// void() ad_demon1_death7 =[ $death7, ad_demon1_death8 ] {};
	QCPP_STATE(51.0f, G->ad_demon1_death8);
}

// ad/ad_mon_demon.qc:244
void ad_demon1_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_death8, 2);
	// void() ad_demon1_death8 =[ $death8, ad_demon1_death9 ] {ad_monster_death_postcheck();};
	QCPP_STATE(52.0f, G->ad_demon1_death9);
	QCPP_CALL(537938, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_demon.qc:245
void ad_demon1_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_death9, 2);
	// void() ad_demon1_death9 =[ $death9, ad_demon1_death9 ] {ad_monster_deadbody_check();};
	QCPP_STATE(53.0f, G->ad_demon1_death9);
	QCPP_CALL(537941, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_demon.qc:249
void ad_demon1_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_die, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "demon/ddeath.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55572, "demon/ddeath.wav"), 1.0f, G->TRUE_);
		// ad_demon1_death1 ();
		qc::ad_demon1_death1();
	}
	// };
}

// ad/ad_mon_demon.qc:264
void ad_monster_demon1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_demon1, 1);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_demon.mdl";
	game::self ().set (&qfields::mdl, game::Str (QSTR(68447, "progs/mon_demon.mdl")));
	// self.ad_headmdl = "progs/h_demon.mdl";
	game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(53708, "progs/h_demon.mdl")));
	// self.ad_gib1mdl = "progs/gib_dmleg1.mdl";  // Left leg
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(68448, "progs/gib_dmleg1.mdl")));
	// self.ad_gib2mdl = "progs/gib_dmleg2.mdl";  // Right leg
	game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(68449, "progs/gib_dmleg2.mdl")));
	// self.ad_gib3mdl = "progs/gib_dmtail.mdl";  // Tail
	game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(68450, "progs/gib_dmtail.mdl")));
	// self.ad_gib4mdl = "progs/gib_dmclaw1.mdl";  // Claw 1
	game::self ().set (&qfields::ad_gib4mdl, game::Str (QSTR(68451, "progs/gib_dmclaw1.mdl")));
	// self.ad_gib5mdl = "progs/gib_dmclaw2.mdl";  // Claw 2
	game::self ().set (&qfields::ad_gib5mdl, game::Str (QSTR(68452, "progs/gib_dmclaw2.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib3mdl.bits ());
	// precache_model (self.ad_gib4mdl);  // Always precache extra models
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib4mdl.bits ());
	// precache_model (self.ad_gib5mdl);  // regardless if picked or not
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib5mdl.bits ());
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_gib1mdl, E(G->self)->ad_gib4mdl);
	}
	// if (random() < 0.5) self.ad_gib2mdl = self.ad_gib5mdl;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_gib2mdl, E(G->self)->ad_gib5mdl);
	}
	// self.ad_gib4mdl = ""; self.ad_gib5mdl = "";
	game::self ().set (&qfields::ad_gib4mdl, game::Str (QSTR(53425, "")));
	game::self ().set (&qfields::ad_gib5mdl, game::Str (QSTR(53425, "")));
	// self.ad_idle_sound = "demon/idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(55576, "demon/idle1.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
	// self.ad_pain_sound = "demon/dpain1.wav";
	game::self ().set (&qfields::ad_pain_sound, game::Str (QSTR(55575, "demon/dpain1.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_pain_sound.bits ());
	// precache_sound ("demon/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55572, "demon/ddeath.wav"));
	// precache_sound ("demon/dhit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55573, "demon/dhit2.wav"));
	// precache_sound ("demon/djump.wav");
	QBUILTIN(qb::precache_sound, QSTR(55574, "demon/djump.wav"));
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// self.ad_sight_sound = "demon/sight2.wav";
	game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(53632, "demon/sight2.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound.bits ());
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.ad_exactskin = 1;
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = 1;
		game::self ().set (&qfields::ad_gib3skin, 1.0f);
		game::self ().set (&qfields::ad_gib2skin, 1.0f);
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (ad_CheckZeroVector(self.ad_idmins)) self.ad_idmins = ad_VEC_HULL2_MIN;
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_idmins) != 0.0f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_idmins, G->VEC_HULL2_MIN_);
	}
	// if (ad_CheckZeroVector(self.ad_idmaxs)) self.ad_idmaxs = ad_VEC_HULL2_MAX;
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_idmaxs) != 0.0f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_idmaxs, G->VEC_HULL2_MAX_);
	}
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// if (self.health < 1) self.health = ad_HP_MONDEMON1;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_GRENSHOT_KNOCK_MIN_);
	}
	// self.ad_gibhealth = -80;
	game::self ().set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;    // takes alot to pain
	game::self ().set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // High pain threshold
	game::self ().set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Tiny feet/nails
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '32 0 10';  // Claw attack offset
	game::self ().set (&qfields::ad_meleeoffset, glm::vec3(32.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was eviscerated by a Fiend\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(56596, " was eviscerated by a Fiend\n")));
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '600 0 250';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_jumpdist, glm::vec3(600.0f, 0.0f, 250.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPDEMONNEAR;
	if (E(G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 538095, G->VR_SHOVE_MINSPEED_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPDEMONFAR;
	if (E(G->self)->ad_jumprange.y <= E(G->self)->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 538101, G->VR_TRAILER_CLEAN_RADIUS_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DemonCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_DemonCheckAttack);
	// self.ad_th_stand = ad_demon1_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_demon1_stand1);
	// self.ad_th_walk = ad_demon1_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_demon1_walk1);
	// self.ad_th_run = ad_demon1_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_demon1_run1);
	// self.ad_th_melee = ad_demon1_atta1;  // one of two attacks
	game::self ().set (&qfields::ad_th_melee, G->ad_demon1_atta1);
	// self.ad_th_jump = ad_demon1_jump1;  // jump attack
	game::self ().set (&qfields::ad_th_jump, G->ad_demon1_jump1);
	// self.ad_th_jumpexit = ad_demon1_jump11;
	game::self ().set (&qfields::ad_th_jumpexit, G->ad_demon1_jump11);
	// self.ad_th_pain = ad_demon1_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_demon1_pain);
	// self.ad_th_die = ad_demon1_die;
	game::self ().set (&qfields::ad_th_die, G->ad_demon1_die);
	// self.ad_classtype = ad_CT_MONDEMON;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONDEMON);
	// self.ad_classgroup = ad_CG_DEMON;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_DEMON);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_demon1_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand1 ();
	QCPP_DONEG();
}
void ad_demon1_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand2 ();
	QCPP_DONEG();
}
void ad_demon1_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand3 ();
	QCPP_DONEG();
}
void ad_demon1_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand4 ();
	QCPP_DONEG();
}
void ad_demon1_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand5 ();
	QCPP_DONEG();
}
void ad_demon1_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand6 ();
	QCPP_DONEG();
}
void ad_demon1_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand7 ();
	QCPP_DONEG();
}
void ad_demon1_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand8 ();
	QCPP_DONEG();
}
void ad_demon1_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand9 ();
	QCPP_DONEG();
}
void ad_demon1_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand10 ();
	QCPP_DONEG();
}
void ad_demon1_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand11 ();
	QCPP_DONEG();
}
void ad_demon1_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand12 ();
	QCPP_DONEG();
}
void ad_demon1_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_stand13 ();
	QCPP_DONEG();
}
void ad_demon1_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_walk1 ();
	QCPP_DONEG();
}
void ad_demon1_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_walk2 ();
	QCPP_DONEG();
}
void ad_demon1_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_walk3 ();
	QCPP_DONEG();
}
void ad_demon1_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_walk4 ();
	QCPP_DONEG();
}
void ad_demon1_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_walk5 ();
	QCPP_DONEG();
}
void ad_demon1_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_walk6 ();
	QCPP_DONEG();
}
void ad_demon1_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_walk7 ();
	QCPP_DONEG();
}
void ad_demon1_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_walk8 ();
	QCPP_DONEG();
}
void ad_demon1_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_run1 ();
	QCPP_DONEG();
}
void ad_demon1_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_run2 ();
	QCPP_DONEG();
}
void ad_demon1_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_run3 ();
	QCPP_DONEG();
}
void ad_demon1_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_run4 ();
	QCPP_DONEG();
}
void ad_demon1_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_run5 ();
	QCPP_DONEG();
}
void ad_demon1_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_run6 ();
	QCPP_DONEG();
}
void ad_Demon_Claw ()
{
	float *const qg = qcvm->globals;
	qc::ad_Demon_Claw (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_demon1_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta1 ();
	QCPP_DONEG();
}
void ad_demon1_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta2 ();
	QCPP_DONEG();
}
void ad_demon1_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta3 ();
	QCPP_DONEG();
}
void ad_demon1_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta4 ();
	QCPP_DONEG();
}
void ad_demon1_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta5 ();
	QCPP_DONEG();
}
void ad_demon1_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta6 ();
	QCPP_DONEG();
}
void ad_demon1_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta7 ();
	QCPP_DONEG();
}
void ad_demon1_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta8 ();
	QCPP_DONEG();
}
void ad_demon1_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta9 ();
	QCPP_DONEG();
}
void ad_demon1_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta10 ();
	QCPP_DONEG();
}
void ad_demon1_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta11 ();
	QCPP_DONEG();
}
void ad_demon1_atta12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta12 ();
	QCPP_DONEG();
}
void ad_demon1_atta13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta13 ();
	QCPP_DONEG();
}
void ad_demon1_atta14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta14 ();
	QCPP_DONEG();
}
void ad_demon1_atta15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_atta15 ();
	QCPP_DONEG();
}
void ad_Demon_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_Demon_JumpTouch ();
	QCPP_DONEG();
}
void ad_demon1_jump1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump1 ();
	QCPP_DONEG();
}
void ad_demon1_jump2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump2 ();
	QCPP_DONEG();
}
void ad_demon1_jump3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump3 ();
	QCPP_DONEG();
}
void ad_demon1_jump4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump4 ();
	QCPP_DONEG();
}
void ad_demon1_jump5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump5 ();
	QCPP_DONEG();
}
void ad_demon1_jump6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump6 ();
	QCPP_DONEG();
}
void ad_demon1_jump7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump7 ();
	QCPP_DONEG();
}
void ad_demon1_jump8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump8 ();
	QCPP_DONEG();
}
void ad_demon1_jump9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump9 ();
	QCPP_DONEG();
}
void ad_demon1_jump10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump10 ();
	QCPP_DONEG();
}
void ad_demon1_jump11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump11 ();
	QCPP_DONEG();
}
void ad_demon1_jump12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_jump12 ();
	QCPP_DONEG();
}
void ad_demon1_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_pain1 ();
	QCPP_DONEG();
}
void ad_demon1_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_pain2 ();
	QCPP_DONEG();
}
void ad_demon1_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_pain3 ();
	QCPP_DONEG();
}
void ad_demon1_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_pain4 ();
	QCPP_DONEG();
}
void ad_demon1_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_pain5 ();
	QCPP_DONEG();
}
void ad_demon1_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_pain6 ();
	QCPP_DONEG();
}
void ad_demon1_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_demon1_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_death1 ();
	QCPP_DONEG();
}
void ad_demon1_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_death2 ();
	QCPP_DONEG();
}
void ad_demon1_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_death3 ();
	QCPP_DONEG();
}
void ad_demon1_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_death4 ();
	QCPP_DONEG();
}
void ad_demon1_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_death5 ();
	QCPP_DONEG();
}
void ad_demon1_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_death6 ();
	QCPP_DONEG();
}
void ad_demon1_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_death7 ();
	QCPP_DONEG();
}
void ad_demon1_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_death8 ();
	QCPP_DONEG();
}
void ad_demon1_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_death9 ();
	QCPP_DONEG();
}
void ad_demon1_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_demon1_die ();
	QCPP_DONEG();
}
void ad_monster_demon1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_demon1 ();
	QCPP_DONEG();
}
} // namespace qct
