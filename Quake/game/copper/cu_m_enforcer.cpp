// cu_m_enforcer.cpp -- the game code of QuakeC's copper/cu_m_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_enforcer.h"
#include "decls/copper_cu.h"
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
constexpr int cu_attack_finished = 4290;
constexpr int cu_attack_state = 4293;
constexpr int effects = 32;
constexpr int yaw_speed = 86;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int solid = 9;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int cu_th_stand = 4281;
constexpr int cu_th_walk = 4282;
constexpr int cu_th_run = 4283;
constexpr int cu_th_pain = 4286;
constexpr int cu_th_die = 4287;
constexpr int cu_th_missile = 4284;
constexpr int cu_th_checkattack = 4288;
constexpr int deathtype = 495;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_m_enforcer.qc:45
glm::vec3 cu_enforcer_muzzle_org ()
{
	QCPP_ENTERF(24288, 1);
	glm::vec3 cu_vec, cu_right, v0;
	// cu_vec = normalize(cu_enemy_vispos() - self.origin);
	QSETV(OFS_RETURN, qc::cu_enemy_vispos());
	cu_vec = qbi::normalize(QV(OFS_RETURN) - E(G->self)->origin);
	// cu_right = cu_CrossProduct(cu_vec, '0 0 1');
	cu_right = qc::cu_CrossProduct(cu_vec, glm::vec3(0.0f, 0.0f, 1.0f));
	// return (self.origin + cu_vec * 24 + cu_right * 6 + '0 0 16');
	v0 = E(G->self)->origin + (cu_vec * 24.0f);
	return QRET((v0 + (cu_right * 6.0f)) + glm::vec3(0.0f, 0.0f, 16.0f));
}

// copper/cu_m_enforcer.qc:54
float cu_enforcer_clear_attack ()
{
	QCPP_ENTERF(24289, 2);
	float t0;
	glm::vec3 cu_spot1, cu_spot2;
	// if (cu_has_invis(self.enemy)) return cu_TRUE; // blast away
	t0 = qc::cu_has_invis(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		return QRET(G->TRUE_);
	}
	// cu_spot1 = cu_enforcer_muzzle_org();
	cu_spot1 = qc::cu_enforcer_muzzle_org();
	// cu_spot2 = cu_enemy_vispos() + self.enemy.view_ofs;
	QSETV(OFS_RETURN, qc::cu_enemy_vispos());
	cu_spot2 = QV(OFS_RETURN) + E(E(G->self)->enemy)->view_ofs;
	// cu_traceline2(cu_spot1, cu_spot2, self, cu_TRACE_WATER);
	qc::cu_traceline2(cu_spot1, cu_spot2, G->self, G->VR_ATT_DAGGER_);
	// if (trace_inopen && trace_inwater) return cu_FALSE; // sight line crossed contents
	if (G->trace_inopen && G->trace_inwater)
	{
		return QRET(0.0f);
	}
	// if (trace_ent != self.enemy) return cu_FALSE;   // don't have a clear shot
	if (G->trace_ent != E(G->self)->enemy)
	{
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_m_enforcer.qc:70
float cu_enforcer_check_attack ()
{
	QCPP_ENTERF(24290, 3);
	float cu_chance, t0;
	// if (time < self.cu_attack_finished) return cu_FALSE;
	if (G->time < E(G->self)->cu_attack_finished)
	{
		return QRET(0.0f);
	}
	// if (cu_enemy_range >= cu_RANGE_FAR) return cu_FALSE;
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(0.0f);
	}
	// if (!cu_enforcer_clear_attack()) return cu_FALSE;
	t0 = qc::cu_enforcer_clear_attack();
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// if (cu_enemy_range == cu_RANGE_MELEE)
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// self.cu_attack_finished = 0;
		QSETF(G->self, fld::cu_attack_finished, 825911, 0.0f);
		// else if (cu_enemy_range == cu_RANGE_NEAR)
	}
	else if (G->cu_enemy_range == G->TRUE_)
	{
		// cu_chance = 0.4;
		cu_chance = 0.400000006f;
		// else if (cu_enemy_range == cu_RANGE_MID)
	}
	else if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
	{
		// cu_chance = 0.2;
		cu_chance = 0.200000003f;
		// else
		// cu_chance = 0;
	}
	else
	{
		cu_chance = 0.0f;
		// if (random() < cu_chance)
	}
	t0 = qbi::random() < cu_chance;
	if (QI(t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		QSETF(G->self, fld::cu_attack_state, 825926, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// cu_ai_attack_finished (2*random());
		qc::cu_ai_attack_finished(2.0f * qbi::random());
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_m_enforcer.qc:100
void cu_enforcer_fire ()
{
	QCPP_ENTERF(24291, 10);
	float t2;
	glm::vec3 cu_org, cu_vec, v0;
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 825935, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, cu_CHAN_WEAPON, "enforcer/enfire.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55589, "enforcer/enfire.wav"), 1.0f, G->TRUE_);
	// cu_org = cu_enforcer_muzzle_org();
	cu_org = qc::cu_enforcer_muzzle_org();
	// cu_vec = normalize(cu_enemy_vispos() - cu_org + cu_enemy_aim_vertical());
	v0 = qc::cu_enemy_vispos() - cu_org;
	cu_vec = qbi::normalize(v0 + qc::cu_enemy_aim_vertical());
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// if (cu_angledif(self.ideal_yaw, self.angles_y) > 80) // no ass lasers
	t2 = qc::cu_angledif(E(G->self)->ideal_yaw, E(G->self)->angles.y) > 80.0f;
	if (QI(t2))
	{
		// cu_vec_x = v_forward_x;
		cu_vec.x = G->v_forward.x;
		// cu_vec_y = v_forward_y;
		cu_vec.y = G->v_forward.y;
		// cu_vec = normalize(cu_vec);
		cu_vec = qbi::normalize(cu_vec);
	}
	// cu_launch_laser(cu_org, cu_vec * 600);
	qc::cu_launch_laser(cu_org, cu_vec * 600.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:122
void cu_enf_stand1 ()
{
	QCPP_ENTERF(24292, 2);
	// void() cu_enf_stand1 =[ $stand1, cu_enf_stand2 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_enf_stand2);
	QCPP_CALL(825969, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:123
void cu_enf_stand2 ()
{
	QCPP_ENTERF(24293, 2);
	// void() cu_enf_stand2 =[ $stand2, cu_enf_stand3 ] {cu_ai_stand();}
	QCPP_STATE(1.0f, G->cu_enf_stand3);
	QCPP_CALL(825972, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:124
void cu_enf_stand3 ()
{
	QCPP_ENTERF(24294, 2);
	// void() cu_enf_stand3 =[ $stand3, cu_enf_stand4 ] {cu_ai_stand();}
	QCPP_STATE(2.0f, G->cu_enf_stand4);
	QCPP_CALL(825975, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:125
void cu_enf_stand4 ()
{
	QCPP_ENTERF(24295, 2);
	// void() cu_enf_stand4 =[ $stand4, cu_enf_stand5 ] {cu_ai_stand();}
	QCPP_STATE(3.0f, G->cu_enf_stand5);
	QCPP_CALL(825978, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:126
void cu_enf_stand5 ()
{
	QCPP_ENTERF(24296, 2);
	// void() cu_enf_stand5 =[ $stand5, cu_enf_stand6 ] {cu_ai_stand();}
	QCPP_STATE(4.0f, G->cu_enf_stand6);
	QCPP_CALL(825981, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:127
void cu_enf_stand6 ()
{
	QCPP_ENTERF(24297, 2);
	// void() cu_enf_stand6 =[ $stand6, cu_enf_stand7 ] {cu_ai_stand();}
	QCPP_STATE(5.0f, G->cu_enf_stand7);
	QCPP_CALL(825984, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:128
void cu_enf_stand7 ()
{
	QCPP_ENTERF(24298, 2);
	// void() cu_enf_stand7 =[ $stand7, cu_enf_stand1 ] {cu_ai_stand();}
	QCPP_STATE(6.0f, G->cu_enf_stand1);
	QCPP_CALL(825987, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:130
void cu_enf_walk1 ()
{
	QCPP_ENTERF(24299, 2);
	bool t0;
	// void() cu_enf_walk1 =[ $walk1 , cu_enf_walk2 ] {
	QCPP_STATE(7.0f, G->cu_enf_walk2);
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "enforcer/idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55591, "enforcer/idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(2);}
	qc::cu_ai_walk(2.0f);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:134
void cu_enf_walk2 ()
{
	QCPP_ENTERF(24300, 3);
	// void() cu_enf_walk2 =[ $walk2 , cu_enf_walk3 ] {cu_ai_walk(4);}
	QCPP_STATE(8.0f, G->cu_enf_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(826004, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:135
void cu_enf_walk3 ()
{
	QCPP_ENTERF(24301, 3);
	// void() cu_enf_walk3 =[ $walk3 , cu_enf_walk4 ] {cu_ai_walk(4);}
	QCPP_STATE(9.0f, G->cu_enf_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(826008, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:136
void cu_enf_walk4 ()
{
	QCPP_ENTERF(24302, 3);
	// void() cu_enf_walk4 =[ $walk4 , cu_enf_walk5 ] {cu_ai_walk(3);}
	QCPP_STATE(10.0f, G->cu_enf_walk5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(826012, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:137
void cu_enf_walk5 ()
{
	QCPP_ENTERF(24303, 3);
	// void() cu_enf_walk5 =[ $walk5 , cu_enf_walk6 ] {cu_ai_walk(1);}
	QCPP_STATE(11.0f, G->cu_enf_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826016, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:138
void cu_enf_walk6 ()
{
	QCPP_ENTERF(24304, 3);
	// void() cu_enf_walk6 =[ $walk6 , cu_enf_walk7 ] {cu_ai_walk(2);}
	QCPP_STATE(12.0f, G->cu_enf_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(826020, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:139
void cu_enf_walk7 ()
{
	QCPP_ENTERF(24305, 3);
	// void() cu_enf_walk7 =[ $walk7 , cu_enf_walk8 ] {cu_ai_walk(2);}
	QCPP_STATE(13.0f, G->cu_enf_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(826024, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:140
void cu_enf_walk8 ()
{
	QCPP_ENTERF(24306, 3);
	// void() cu_enf_walk8 =[ $walk8 , cu_enf_walk9 ] {cu_ai_walk(1);}
	QCPP_STATE(14.0f, G->cu_enf_walk9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826028, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:141
void cu_enf_walk9 ()
{
	QCPP_ENTERF(24307, 3);
	// void() cu_enf_walk9 =[ $walk9 , cu_enf_walk10 ] {cu_ai_walk(2);}
	QCPP_STATE(15.0f, G->cu_enf_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(826032, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:142
void cu_enf_walk10 ()
{
	QCPP_ENTERF(24308, 3);
	// void() cu_enf_walk10 =[ $walk10, cu_enf_walk11 ] {cu_ai_walk(4);}
	QCPP_STATE(16.0f, G->cu_enf_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(826036, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:143
void cu_enf_walk11 ()
{
	QCPP_ENTERF(24309, 3);
	// void() cu_enf_walk11 =[ $walk11, cu_enf_walk12 ] {cu_ai_walk(4);}
	QCPP_STATE(17.0f, G->cu_enf_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(826040, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:144
void cu_enf_walk12 ()
{
	QCPP_ENTERF(24310, 3);
	// void() cu_enf_walk12 =[ $walk12, cu_enf_walk13 ] {cu_ai_walk(1);}
	QCPP_STATE(18.0f, G->cu_enf_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826044, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:145
void cu_enf_walk13 ()
{
	QCPP_ENTERF(24311, 3);
	// void() cu_enf_walk13 =[ $walk13, cu_enf_walk14 ] {cu_ai_walk(2);}
	QCPP_STATE(19.0f, G->cu_enf_walk14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(826048, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:146
void cu_enf_walk14 ()
{
	QCPP_ENTERF(24312, 3);
	// void() cu_enf_walk14 =[ $walk14, cu_enf_walk15 ] {cu_ai_walk(3);}
	QCPP_STATE(20.0f, G->cu_enf_walk15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(826052, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:147
void cu_enf_walk15 ()
{
	QCPP_ENTERF(24313, 3);
	// void() cu_enf_walk15 =[ $walk15, cu_enf_walk16 ] {cu_ai_walk(4);}
	QCPP_STATE(21.0f, G->cu_enf_walk16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(826056, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:148
void cu_enf_walk16 ()
{
	QCPP_ENTERF(24314, 3);
	// void() cu_enf_walk16 =[ $walk16, cu_enf_walk1 ] {cu_ai_walk(2);}
	QCPP_STATE(22.0f, G->cu_enf_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(826060, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:150
void cu_enf_run1 ()
{
	QCPP_ENTERF(24315, 2);
	// void() cu_enf_run1 =[ $run1  , cu_enf_run2 ] {
	QCPP_STATE(23.0f, G->cu_enf_run2);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random() < 0.200000003f && G->time > E(G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "enforcer/idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55591, "enforcer/idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// self.yaw_speed = 20;
	QSETF(G->self, fld::yaw_speed, 826076, 20.0f);
	// cu_ai_run(18);
	qc::cu_ai_run(18.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:156
void cu_enf_run2 ()
{
	QCPP_ENTERF(24316, 3);
	// void() cu_enf_run2 =[ $run2  , cu_enf_run3 ] {cu_ai_run(14);}
	QCPP_STATE(24.0f, G->cu_enf_run3);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(826083, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:157
void cu_enf_run3 ()
{
	QCPP_ENTERF(24317, 3);
	// void() cu_enf_run3 =[ $run3  , cu_enf_run4 ] {cu_ai_run(7);}
	QCPP_STATE(25.0f, G->cu_enf_run4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(826087, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:158
void cu_enf_run4 ()
{
	QCPP_ENTERF(24318, 3);
	// void() cu_enf_run4 =[ $run4  , cu_enf_run5 ] {cu_ai_run(12);}
	QCPP_STATE(26.0f, G->cu_enf_run5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(826091, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:159
void cu_enf_run5 ()
{
	QCPP_ENTERF(24319, 3);
	// void() cu_enf_run5 =[ $run5  , cu_enf_run6 ] {cu_ai_run(14);}
	QCPP_STATE(27.0f, G->cu_enf_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(826095, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:160
void cu_enf_run6 ()
{
	QCPP_ENTERF(24320, 3);
	// void() cu_enf_run6 =[ $run6  , cu_enf_run7 ] {cu_ai_run(14);}
	QCPP_STATE(28.0f, G->cu_enf_run7);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(826099, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:161
void cu_enf_run7 ()
{
	QCPP_ENTERF(24321, 3);
	// void() cu_enf_run7 =[ $run7  , cu_enf_run8 ] {cu_ai_run(7);}
	QCPP_STATE(29.0f, G->cu_enf_run8);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(826103, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:162
void cu_enf_run8 ()
{
	QCPP_ENTERF(24322, 3);
	// void() cu_enf_run8 =[ $run8  , cu_enf_run1 ] {cu_ai_run(11);}
	QCPP_STATE(30.0f, G->cu_enf_run1);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(826107, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:165
float cu_enf_shouldbreak ()
{
	QCPP_ENTERF(24323, 2);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (!cu_alive(self.enemy) || self.enemy.cu_customflags & cu_CFL_LIMBO )
	t0 = !qc::cu_alive(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		t1 = QI((float)((int)E(E(G->self)->enemy)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
	}
	if (t0 || QF(t1))
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_enemy_range = cu_range(self.enemy);
	G->cu_enemy_range = qc::cu_range(QI(QF(E(G->self)->enemy)));
	// if (cu_enemy_range >= cu_RANGE_TOOFAR)
	if (G->cu_enemy_range >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (cu_angledif(self.ideal_yaw, self.angles_y) > 80) // player got behind us
	t0 = qc::cu_angledif(E(G->self)->ideal_yaw, E(G->self)->angles.y) > 80.0f;
	if (QI(t0))
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if ((cu_has_invis(self.enemy) || cu_enemy_range >= cu_RANGE_FAR) && random() > 0.80)
	t0 = qc::cu_has_invis(QI(QF(E(G->self)->enemy)));
	t1 = QI(G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || QF(t1);
	if (QI(t0))
	{
		t1 = QI(qbi::random() > 0.800000012f);
	}
	if (t0 && QF(t1))
	{
		// cu_ai_attack_finished(0.25 + random());
		qc::cu_ai_attack_finished(0.25f + qbi::random());
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (!cu_enforcer_clear_attack())
	t0 = qc::cu_enforcer_clear_attack();
	if (!QI(t0))
	{
		// cu_ai_attack_finished(1 + random());
		qc::cu_ai_attack_finished(1.0f + qbi::random());
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_m_enforcer.qc:191
void cu_enf_atk1 ()
{
	QCPP_ENTERF(24324, 4);
	// void() cu_enf_atk1 =[ $attack1, cu_enf_atk2 ] {self.yaw_speed = 30; cu_ai_face();}
	QCPP_STATE(31.0f, G->cu_enf_atk2);
	QSETF(G->self, fld::yaw_speed, 826155, 30.0f);
	qc::cu_ai_face();
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:192
void cu_enf_atk2 ()
{
	QCPP_ENTERF(24325, 2);
	// void() cu_enf_atk2 =[ $attack2, cu_enf_atk3 ] {cu_ai_face();}
	QCPP_STATE(32.0f, G->cu_enf_atk3);
	QCPP_CALL(826160, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:193
void cu_enf_atk3 ()
{
	QCPP_ENTERF(24326, 2);
	// void() cu_enf_atk3 =[ $attack3, cu_enf_atk4 ] {cu_ai_face();}
	QCPP_STATE(33.0f, G->cu_enf_atk4);
	QCPP_CALL(826163, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:194
void cu_enf_atk4 ()
{
	QCPP_ENTERF(24327, 2);
	// void() cu_enf_atk4 =[ $attack4, cu_enf_atk5 ] {cu_ai_face();}
	QCPP_STATE(34.0f, G->cu_enf_atk5);
	QCPP_CALL(826166, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:195
void cu_enf_atk5 ()
{
	QCPP_ENTERF(24328, 2);
	// void() cu_enf_atk5 =[ $attack5, cu_enf_atk6 ] {cu_ai_face();}
	QCPP_STATE(35.0f, G->cu_enf_atk6);
	QCPP_CALL(826169, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:196
void cu_enf_atk6 ()
{
	QCPP_ENTERF(24329, 2);
	// void() cu_enf_atk6 =[ $attack6, cu_enf_atk7 ] {cu_enforcer_fire(); if (cu_skill==3) {cu_ai_face(); self.nextthink = time + 0.08; self.think = cu_enf_atk7nm;} }
	QCPP_STATE(36.0f, G->cu_enf_atk7);
	qc::cu_enforcer_fire();
	if (G->cu_skill == 3.0f)
	{
		qc::cu_ai_face();
		QSETF(G->self, fld::nextthink, 826177, G->time + 0.0799999982f);
		QSETI(G->self, fld::think, 826179, G->cu_enf_atk7nm);
	}
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:197
void cu_enf_atk7 ()
{
	QCPP_ENTERF(24330, 2);
	// void() cu_enf_atk7 =[ $attack7, cu_enf_atk8 ] {cu_ai_face(); }
	QCPP_STATE(37.0f, G->cu_enf_atk8);
	QCPP_CALL(826183, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:198
void cu_enf_atk8 ()
{
	QCPP_ENTERF(24331, 2);
	// void() cu_enf_atk8 =[ $attack8, cu_enf_atk9 ] {cu_ai_face(); }
	QCPP_STATE(38.0f, G->cu_enf_atk9);
	QCPP_CALL(826186, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:199
void cu_enf_atk9 ()
{
	QCPP_ENTERF(24332, 2);
	float t0;
	// void() cu_enf_atk9 =[ $attack9, cu_enf_atk10 ] {cu_ai_face(); if (!cu_enf_shouldbreak()) self.think = cu_enf_atk6; }
	QCPP_STATE(39.0f, G->cu_enf_atk10);
	qc::cu_ai_face();
	t0 = qc::cu_enf_shouldbreak();
	if (!QI(t0))
	{
		QSETI(G->self, fld::think, 826193, G->cu_enf_atk6);
	}
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:200
void cu_enf_atk10 ()
{
	QCPP_ENTERF(24333, 4);
	// void() cu_enf_atk10 =[ $attack10, cu_enf_run1 ] {self.yaw_speed = 20; cu_ai_face();}
	QCPP_STATE(40.0f, G->cu_enf_run1);
	QSETF(G->self, fld::yaw_speed, 826197, 20.0f);
	qc::cu_ai_face();
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:202
void cu_enf_atk7nm ()
{
	QCPP_ENTERF(24334, 2);
	// void() cu_enf_atk7nm =[ $attack7, cu_enf_atk8nm ] {cu_ai_face(); self.nextthink = time + 0.08;}
	QCPP_STATE(37.0f, G->cu_enf_atk8nm);
	qc::cu_ai_face();
	QSETF(G->self, fld::nextthink, 826204, G->time + 0.0799999982f);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:203
void cu_enf_atk8nm ()
{
	QCPP_ENTERF(24335, 2);
	// void() cu_enf_atk8nm =[ $attack6, cu_enf_atk7 ] {cu_ai_face(); cu_enforcer_fire(); }
	QCPP_STATE(36.0f, G->cu_enf_atk7);
	QCPP_CALL(826208, 0, qct::cu_ai_face);
	QCPP_CALL(826209, 0, qct::cu_enforcer_fire);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:205
void cu_enf_paina1 ()
{
	QCPP_ENTERF(24336, 3);
	// void() cu_enf_paina1 =[ $paina1, cu_enf_paina2 ] {cu_PainFinished(1);}
	QCPP_STATE(66.0f, G->cu_enf_paina2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826213, 1, qct::cu_PainFinished);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:206
void cu_enf_paina2 ()
{
	QCPP_ENTERF(24337, 2);
	// void() cu_enf_paina2 =[ $paina2, cu_enf_paina3 ] {}
	QCPP_STATE(67.0f, G->cu_enf_paina3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:207
void cu_enf_paina3 ()
{
	QCPP_ENTERF(24338, 2);
	// void() cu_enf_paina3 =[ $paina3, cu_enf_paina4 ] {}
	QCPP_STATE(68.0f, G->cu_enf_paina4);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:208
void cu_enf_paina4 ()
{
	QCPP_ENTERF(24339, 2);
	// void() cu_enf_paina4 =[ $paina4, cu_enf_run1 ] {}
	QCPP_STATE(69.0f, G->cu_enf_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:210
void cu_enf_painb1 ()
{
	QCPP_ENTERF(24340, 3);
	// void() cu_enf_painb1 =[ $painb1, cu_enf_painb2 ] {cu_PainFinished(1);}
	QCPP_STATE(70.0f, G->cu_enf_painb2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826223, 1, qct::cu_PainFinished);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:211
void cu_enf_painb2 ()
{
	QCPP_ENTERF(24341, 2);
	// void() cu_enf_painb2 =[ $painb2, cu_enf_painb3 ] {}
	QCPP_STATE(71.0f, G->cu_enf_painb3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:212
void cu_enf_painb3 ()
{
	QCPP_ENTERF(24342, 2);
	// void() cu_enf_painb3 =[ $painb3, cu_enf_painb4 ] {}
	QCPP_STATE(72.0f, G->cu_enf_painb4);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:213
void cu_enf_painb4 ()
{
	QCPP_ENTERF(24343, 2);
	// void() cu_enf_painb4 =[ $painb4, cu_enf_painb5 ] {}
	QCPP_STATE(73.0f, G->cu_enf_painb5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:214
void cu_enf_painb5 ()
{
	QCPP_ENTERF(24344, 2);
	// void() cu_enf_painb5 =[ $painb5, cu_enf_run1 ] {}
	QCPP_STATE(74.0f, G->cu_enf_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:216
void cu_enf_painc1 ()
{
	QCPP_ENTERF(24345, 3);
	// void() cu_enf_painc1 =[ $painc1, cu_enf_painc2 ] {cu_PainFinished(1);}
	QCPP_STATE(75.0f, G->cu_enf_painc2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826235, 1, qct::cu_PainFinished);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:217
void cu_enf_painc2 ()
{
	QCPP_ENTERF(24346, 2);
	// void() cu_enf_painc2 =[ $painc2, cu_enf_painc3 ] {}
	QCPP_STATE(76.0f, G->cu_enf_painc3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:218
void cu_enf_painc3 ()
{
	QCPP_ENTERF(24347, 2);
	// void() cu_enf_painc3 =[ $painc3, cu_enf_painc4 ] {}
	QCPP_STATE(77.0f, G->cu_enf_painc4);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:219
void cu_enf_painc4 ()
{
	QCPP_ENTERF(24348, 2);
	// void() cu_enf_painc4 =[ $painc4, cu_enf_painc5 ] {}
	QCPP_STATE(78.0f, G->cu_enf_painc5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:220
void cu_enf_painc5 ()
{
	QCPP_ENTERF(24349, 2);
	// void() cu_enf_painc5 =[ $painc5, cu_enf_painc6 ] {}
	QCPP_STATE(79.0f, G->cu_enf_painc6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:221
void cu_enf_painc6 ()
{
	QCPP_ENTERF(24350, 2);
	// void() cu_enf_painc6 =[ $painc6, cu_enf_painc7 ] {}
	QCPP_STATE(80.0f, G->cu_enf_painc7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:222
void cu_enf_painc7 ()
{
	QCPP_ENTERF(24351, 2);
	// void() cu_enf_painc7 =[ $painc7, cu_enf_painc8 ] {}
	QCPP_STATE(81.0f, G->cu_enf_painc8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:223
void cu_enf_painc8 ()
{
	QCPP_ENTERF(24352, 2);
	// void() cu_enf_painc8 =[ $painc8, cu_enf_run1 ] {}
	QCPP_STATE(82.0f, G->cu_enf_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:225
void cu_enf_paind1 ()
{
	QCPP_ENTERF(24353, 3);
	// void() cu_enf_paind1 =[ $paind1, cu_enf_paind2 ] {cu_PainFinished(2);}
	QCPP_STATE(83.0f, G->cu_enf_paind2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(826253, 1, qct::cu_PainFinished);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:226
void cu_enf_paind2 ()
{
	QCPP_ENTERF(24354, 2);
	// void() cu_enf_paind2 =[ $paind2, cu_enf_paind3 ] {}
	QCPP_STATE(84.0f, G->cu_enf_paind3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:227
void cu_enf_paind3 ()
{
	QCPP_ENTERF(24355, 2);
	// void() cu_enf_paind3 =[ $paind3, cu_enf_paind4 ] {}
	QCPP_STATE(85.0f, G->cu_enf_paind4);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:228
void cu_enf_paind4 ()
{
	QCPP_ENTERF(24356, 3);
	// void() cu_enf_paind4 =[ $paind4, cu_enf_paind5 ] {cu_ai_painforward(2);}
	QCPP_STATE(86.0f, G->cu_enf_paind5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(826261, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:229
void cu_enf_paind5 ()
{
	QCPP_ENTERF(24357, 3);
	// void() cu_enf_paind5 =[ $paind5, cu_enf_paind6 ] {cu_ai_painforward(1);}
	QCPP_STATE(87.0f, G->cu_enf_paind6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826265, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:230
void cu_enf_paind6 ()
{
	QCPP_ENTERF(24358, 2);
	// void() cu_enf_paind6 =[ $paind6, cu_enf_paind7 ] {}
	QCPP_STATE(88.0f, G->cu_enf_paind7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:231
void cu_enf_paind7 ()
{
	QCPP_ENTERF(24359, 2);
	// void() cu_enf_paind7 =[ $paind7, cu_enf_paind8 ] {}
	QCPP_STATE(89.0f, G->cu_enf_paind8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:232
void cu_enf_paind8 ()
{
	QCPP_ENTERF(24360, 2);
	// void() cu_enf_paind8 =[ $paind8, cu_enf_paind9 ] {}
	QCPP_STATE(90.0f, G->cu_enf_paind9);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:233
void cu_enf_paind9 ()
{
	QCPP_ENTERF(24361, 2);
	// void() cu_enf_paind9 =[ $paind9, cu_enf_paind10 ] {}
	QCPP_STATE(91.0f, G->cu_enf_paind10);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:234
void cu_enf_paind10 ()
{
	QCPP_ENTERF(24362, 2);
	// void() cu_enf_paind10 =[ $paind10, cu_enf_paind11 ] {}
	QCPP_STATE(92.0f, G->cu_enf_paind11);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:235
void cu_enf_paind11 ()
{
	QCPP_ENTERF(24363, 3);
	// void() cu_enf_paind11 =[ $paind11, cu_enf_paind12 ] {cu_ai_painforward(1);}
	QCPP_STATE(93.0f, G->cu_enf_paind12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826279, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:236
void cu_enf_paind12 ()
{
	QCPP_ENTERF(24364, 3);
	// void() cu_enf_paind12 =[ $paind12, cu_enf_paind13 ] {cu_ai_painforward(1);}
	QCPP_STATE(94.0f, G->cu_enf_paind13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826283, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:237
void cu_enf_paind13 ()
{
	QCPP_ENTERF(24365, 3);
	// void() cu_enf_paind13 =[ $paind13, cu_enf_paind14 ] {cu_ai_painforward(1);}
	QCPP_STATE(95.0f, G->cu_enf_paind14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826287, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:238
void cu_enf_paind14 ()
{
	QCPP_ENTERF(24366, 2);
	// void() cu_enf_paind14 =[ $paind14, cu_enf_paind15 ] {}
	QCPP_STATE(96.0f, G->cu_enf_paind15);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:239
void cu_enf_paind15 ()
{
	QCPP_ENTERF(24367, 2);
	// void() cu_enf_paind15 =[ $paind15, cu_enf_paind16 ] {}
	QCPP_STATE(97.0f, G->cu_enf_paind16);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:240
void cu_enf_paind16 ()
{
	QCPP_ENTERF(24368, 3);
	// void() cu_enf_paind16 =[ $paind16, cu_enf_paind17 ] {cu_ai_pain(1);}
	QCPP_STATE(98.0f, G->cu_enf_paind17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826295, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:241
void cu_enf_paind17 ()
{
	QCPP_ENTERF(24369, 3);
	// void() cu_enf_paind17 =[ $paind17, cu_enf_paind18 ] {cu_ai_pain(1);}
	QCPP_STATE(99.0f, G->cu_enf_paind18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(826299, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:242
void cu_enf_paind18 ()
{
	QCPP_ENTERF(24370, 2);
	// void() cu_enf_paind18 =[ $paind18, cu_enf_paind19 ] {}
	QCPP_STATE(100.0f, G->cu_enf_paind19);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:243
void cu_enf_paind19 ()
{
	QCPP_ENTERF(24371, 2);
	// void() cu_enf_paind19 =[ $paind19, cu_enf_run1 ] {}
	QCPP_STATE(101.0f, G->cu_enf_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:246
void cu_enf_pain (int, float)
{
	QCPP_ENTERF(24372, 3);
	float cu_r;
	// if (self.cu_pain_finished > time)
	if (E(G->self)->cu_pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.yaw_speed = 20;
	QSETF(G->self, fld::yaw_speed, 826309, 20.0f);
	// cu_r = random();
	cu_r = qbi::random();
	// if (cu_skill == 3) cu_r *= 0.75; // nightmare: longest stun is very rare
	if (G->cu_skill == 3.0f)
	{
		cu_r = cu_r * 0.75f;
	}
	// if (cu_r < 0.5)
	if (cu_r < 0.5f)
	{
		// sound (self, cu_CHAN_VOICE, "enforcer/pain1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55592, "enforcer/pain1.wav"), 1.0f, G->TRUE_);
		// else
		// sound (self, cu_CHAN_VOICE, "enforcer/pain2.wav", 1, cu_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55593, "enforcer/pain2.wav"), 1.0f, G->TRUE_);
		// if (cu_r < 0.2)
	}
	if (cu_r < 0.200000003f)
	{
		// cu_enf_paina1 ();
		qc::cu_enf_paina1();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_r < 0.4)
	if (cu_r < 0.400000006f)
	{
		// cu_enf_painb1 ();
		qc::cu_enf_painb1();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_r < 0.7)
	if (cu_r < 0.699999988f)
	{
		// cu_enf_painc1 ();
		qc::cu_enf_painc1();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_enf_paind1 ();
	qc::cu_enf_paind1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:276
void cu_enf_die1 ()
{
	QCPP_ENTERF(24373, 2);
	// void() cu_enf_die1 =[ $death1, cu_enf_die2 ] {}
	QCPP_STATE(41.0f, G->cu_enf_die2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:277
void cu_enf_die2 ()
{
	QCPP_ENTERF(24374, 2);
	// void() cu_enf_die2 =[ $death2, cu_enf_die3 ] {}
	QCPP_STATE(42.0f, G->cu_enf_die3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:278
void cu_enf_die3 ()
{
	QCPP_ENTERF(24375, 4);
	// void() cu_enf_die3 =[ $death3, cu_enf_die4 ] {
	QCPP_STATE(43.0f, G->cu_enf_die4);
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 826350, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:283
void cu_enf_die4 ()
{
	QCPP_ENTERF(24376, 3);
	// void() cu_enf_die4 =[ $death4, cu_enf_die5 ] {cu_ai_forward(14);}
	QCPP_STATE(44.0f, G->cu_enf_die5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(826355, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:284
void cu_enf_die5 ()
{
	QCPP_ENTERF(24377, 3);
	// void() cu_enf_die5 =[ $death5, cu_enf_die6 ] {cu_ai_forward(2);}
	QCPP_STATE(45.0f, G->cu_enf_die6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(826359, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:285
void cu_enf_die6 ()
{
	QCPP_ENTERF(24378, 2);
	// void() cu_enf_die6 =[ $death6, cu_enf_die7 ] {}
	QCPP_STATE(46.0f, G->cu_enf_die7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:286
void cu_enf_die7 ()
{
	QCPP_ENTERF(24379, 2);
	// void() cu_enf_die7 =[ $death7, cu_enf_die8 ] {}
	QCPP_STATE(47.0f, G->cu_enf_die8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:287
void cu_enf_die8 ()
{
	QCPP_ENTERF(24380, 2);
	// void() cu_enf_die8 =[ $death8, cu_enf_die9 ] {}
	QCPP_STATE(48.0f, G->cu_enf_die9);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:288
void cu_enf_die9 ()
{
	QCPP_ENTERF(24381, 3);
	// void() cu_enf_die9 =[ $death9, cu_enf_die10 ] {cu_ai_forward(3);}
	QCPP_STATE(49.0f, G->cu_enf_die10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(826369, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:289
void cu_enf_die10 ()
{
	QCPP_ENTERF(24382, 3);
	// void() cu_enf_die10 =[ $death10, cu_enf_die11 ] {cu_ai_forward(5);}
	QCPP_STATE(50.0f, G->cu_enf_die11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(826373, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:290
void cu_enf_die11 ()
{
	QCPP_ENTERF(24383, 3);
	// void() cu_enf_die11 =[ $death11, cu_enf_die12 ] {cu_ai_forward(5);}
	QCPP_STATE(51.0f, G->cu_enf_die12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(826377, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:291
void cu_enf_die12 ()
{
	QCPP_ENTERF(24384, 3);
	// void() cu_enf_die12 =[ $death12, cu_enf_die13 ] {cu_ai_forward(5);}
	QCPP_STATE(52.0f, G->cu_enf_die13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(826381, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:292
void cu_enf_die13 ()
{
	QCPP_ENTERF(24385, 2);
	// void() cu_enf_die13 =[ $death13, cu_enf_die14 ] {}
	QCPP_STATE(53.0f, G->cu_enf_die14);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:293
void cu_enf_die14 ()
{
	QCPP_ENTERF(24386, 2);
	// void() cu_enf_die14 =[ $death14, cu_SUB_Null ] {}
	QCPP_STATE(54.0f, G->cu_SUB_Null);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:295
void cu_enf_fdie1 ()
{
	QCPP_ENTERF(24387, 2);
	// void() cu_enf_fdie1 =[ $fdeath1, cu_enf_fdie2 ] {}
	QCPP_STATE(55.0f, G->cu_enf_fdie2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:296
void cu_enf_fdie2 ()
{
	QCPP_ENTERF(24388, 2);
	// void() cu_enf_fdie2 =[ $fdeath2, cu_enf_fdie3 ] {}
	QCPP_STATE(56.0f, G->cu_enf_fdie3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:297
void cu_enf_fdie3 ()
{
	QCPP_ENTERF(24389, 4);
	// void() cu_enf_fdie3 =[ $fdeath3, cu_enf_fdie4 ] {
	QCPP_STATE(57.0f, G->cu_enf_fdie4);
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 826392, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:302
void cu_enf_fdie4 ()
{
	QCPP_ENTERF(24390, 2);
	// void() cu_enf_fdie4 =[ $fdeath4, cu_enf_fdie5 ] {}
	QCPP_STATE(58.0f, G->cu_enf_fdie5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:303
void cu_enf_fdie5 ()
{
	QCPP_ENTERF(24391, 2);
	// void() cu_enf_fdie5 =[ $fdeath5, cu_enf_fdie6 ] {}
	QCPP_STATE(59.0f, G->cu_enf_fdie6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:304
void cu_enf_fdie6 ()
{
	QCPP_ENTERF(24392, 2);
	// void() cu_enf_fdie6 =[ $fdeath6, cu_enf_fdie7 ] {}
	QCPP_STATE(60.0f, G->cu_enf_fdie7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:305
void cu_enf_fdie7 ()
{
	QCPP_ENTERF(24393, 2);
	// void() cu_enf_fdie7 =[ $fdeath7, cu_enf_fdie8 ] {}
	QCPP_STATE(61.0f, G->cu_enf_fdie8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:306
void cu_enf_fdie8 ()
{
	QCPP_ENTERF(24394, 2);
	// void() cu_enf_fdie8 =[ $fdeath8, cu_enf_fdie9 ] {}
	QCPP_STATE(62.0f, G->cu_enf_fdie9);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:307
void cu_enf_fdie9 ()
{
	QCPP_ENTERF(24395, 2);
	// void() cu_enf_fdie9 =[ $fdeath9, cu_enf_fdie10 ] {}
	QCPP_STATE(63.0f, G->cu_enf_fdie10);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:308
void cu_enf_fdie10 ()
{
	QCPP_ENTERF(24396, 2);
	// void() cu_enf_fdie10 =[ $fdeath10, cu_enf_fdie11 ] {}
	QCPP_STATE(64.0f, G->cu_enf_fdie11);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:309
void cu_enf_fdie11 ()
{
	QCPP_ENTERF(24397, 2);
	// void() cu_enf_fdie11 =[ $fdeath11, cu_SUB_Null ] {}
	QCPP_STATE(65.0f, G->cu_SUB_Null);
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:313
void cu_enf_die ()
{
	QCPP_ENTERF(24398, 3);
	float t0;
	// if (self.health < -35)
	if (E(G->self)->health < -35.0f)
	{
		// cu_Gib ("progs/h_mega.mdl", self.health);
		qc::cu_Gib(QSTR(53706, "progs/h_mega.mdl"), E(G->self)->health);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_VOICE, "enforcer/death1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55588, "enforcer/death1.wav"), 1.0f, G->TRUE_);
	// if (random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// cu_enf_die1 ();
		qc::cu_enf_die1();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_enf_fdie1 ();
	qc::cu_enf_fdie1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:331
void cu_monster_enforcer_spawn ()
{
	QCPP_ENTERF(24399, 7);
	// self.classname = "monster_enforcer";
	QSETI(G->self, fld::classname, 826431, QSTR(53646, "monster_enforcer"));
	// self.solid = cu_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 826433, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/enforcer.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55470, "progs/enforcer.mdl"));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.health = 80;
	QSETF(G->self, fld::health, 826442, 80.0f);
	// self.cu_th_stand = cu_enf_stand1;
	QSETI(G->self, fld::cu_th_stand, 826444, G->cu_enf_stand1);
	// self.cu_th_walk = cu_enf_walk1;
	QSETI(G->self, fld::cu_th_walk, 826446, G->cu_enf_walk1);
	// self.cu_th_run = cu_enf_run1;
	QSETI(G->self, fld::cu_th_run, 826448, G->cu_enf_run1);
	// self.cu_th_pain = cu_enf_pain;
	QSETI(G->self, fld::cu_th_pain, 826450, G->cu_enf_pain);
	// self.cu_th_die = cu_enf_die;
	QSETI(G->self, fld::cu_th_die, 826452, G->cu_enf_die);
	// self.cu_th_missile = cu_enf_atk1;
	QSETI(G->self, fld::cu_th_missile, 826454, G->cu_enf_atk1);
	// self.cu_th_checkattack = cu_enforcer_check_attack;
	QSETI(G->self, fld::cu_th_checkattack, 826456, G->cu_enforcer_check_attack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was blasted by an Enforcer";
		QSETI(G->self, fld::deathtype, 826461, QSTR(76135, "was blasted by an Enforcer"));
	}
	// cu_walkmonster_start();
	qc::cu_walkmonster_start();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_enforcer.qc:356
void cu_monster_enforcer_spawner ()
{
	QCPP_ENTERF(24400, 2);
	// void() cu_monster_enforcer_spawner = {cu_mon_spawner_use(cu_monster_enforcer_spawn);}
	I(OFS_PARM0) = G->cu_monster_enforcer_spawn;
	QCPP_CALL(826466, 1, qct::cu_mon_spawner_use);
	QCPP_LEAVE(); return;
}

/*cu:QUAKED monster_enforcer (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Enforcer, 80 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry
"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_enforcer.qc:378
void cu_monster_enforcer ()
{
	QCPP_ENTERF(24401, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model2 ("progs/enforcer.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55470, "progs/enforcer.mdl"));
	// precache_model2 ("progs/h_mega.mdl");
	QBUILTIN(qb::precache_model2, QSTR(53706, "progs/h_mega.mdl"));
	// precache_model2 ("progs/laser.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55587, "progs/laser.mdl"));
	// precache_sound2 ("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55588, "enforcer/death1.wav"));
	// precache_sound2 ("enforcer/enfire.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55589, "enforcer/enfire.wav"));
	// precache_sound2 ("enforcer/enfstop.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55590, "enforcer/enfstop.wav"));
	// precache_sound2 ("enforcer/idle1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55591, "enforcer/idle1.wav"));
	// precache_sound2 ("enforcer/pain1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55592, "enforcer/pain1.wav"));
	// precache_sound2 ("enforcer/pain2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55593, "enforcer/pain2.wav"));
	// precache_sound2 ("enforcer/sight1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53647, "enforcer/sight1.wav"));
	// precache_sound2 ("enforcer/sight2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53648, "enforcer/sight2.wav"));
	// precache_sound2 ("enforcer/sight3.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53649, "enforcer/sight3.wav"));
	// precache_sound2 ("enforcer/sight4.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53650, "enforcer/sight4.wav"));
	// self.health = 80;
	QSETF(G->self, fld::health, 826507, 80.0f);
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_enforcer_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_enforcer_spawner) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_enforcer_spawn();
	qc::cu_monster_enforcer_spawn();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_enforcer_muzzle_org ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_enforcer_muzzle_org ();
	QSETV(OFS_RETURN, r);
}
void cu_enforcer_clear_attack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_enforcer_clear_attack ();
}
void cu_enforcer_check_attack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_enforcer_check_attack ();
}
void cu_enforcer_fire ()
{
	float *const qg = qcvm->globals;
	qc::cu_enforcer_fire ();
	QCPP_DONEG();
}
void cu_enf_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_stand1 ();
	QCPP_DONEG();
}
void cu_enf_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_stand2 ();
	QCPP_DONEG();
}
void cu_enf_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_stand3 ();
	QCPP_DONEG();
}
void cu_enf_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_stand4 ();
	QCPP_DONEG();
}
void cu_enf_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_stand5 ();
	QCPP_DONEG();
}
void cu_enf_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_stand6 ();
	QCPP_DONEG();
}
void cu_enf_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_stand7 ();
	QCPP_DONEG();
}
void cu_enf_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk1 ();
	QCPP_DONEG();
}
void cu_enf_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk2 ();
	QCPP_DONEG();
}
void cu_enf_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk3 ();
	QCPP_DONEG();
}
void cu_enf_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk4 ();
	QCPP_DONEG();
}
void cu_enf_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk5 ();
	QCPP_DONEG();
}
void cu_enf_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk6 ();
	QCPP_DONEG();
}
void cu_enf_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk7 ();
	QCPP_DONEG();
}
void cu_enf_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk8 ();
	QCPP_DONEG();
}
void cu_enf_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk9 ();
	QCPP_DONEG();
}
void cu_enf_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk10 ();
	QCPP_DONEG();
}
void cu_enf_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk11 ();
	QCPP_DONEG();
}
void cu_enf_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk12 ();
	QCPP_DONEG();
}
void cu_enf_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk13 ();
	QCPP_DONEG();
}
void cu_enf_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk14 ();
	QCPP_DONEG();
}
void cu_enf_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk15 ();
	QCPP_DONEG();
}
void cu_enf_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_walk16 ();
	QCPP_DONEG();
}
void cu_enf_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_run1 ();
	QCPP_DONEG();
}
void cu_enf_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_run2 ();
	QCPP_DONEG();
}
void cu_enf_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_run3 ();
	QCPP_DONEG();
}
void cu_enf_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_run4 ();
	QCPP_DONEG();
}
void cu_enf_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_run5 ();
	QCPP_DONEG();
}
void cu_enf_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_run6 ();
	QCPP_DONEG();
}
void cu_enf_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_run7 ();
	QCPP_DONEG();
}
void cu_enf_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_run8 ();
	QCPP_DONEG();
}
void cu_enf_shouldbreak ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_enf_shouldbreak ();
}
void cu_enf_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk1 ();
	QCPP_DONEG();
}
void cu_enf_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk2 ();
	QCPP_DONEG();
}
void cu_enf_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk3 ();
	QCPP_DONEG();
}
void cu_enf_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk4 ();
	QCPP_DONEG();
}
void cu_enf_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk5 ();
	QCPP_DONEG();
}
void cu_enf_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk6 ();
	QCPP_DONEG();
}
void cu_enf_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk7 ();
	QCPP_DONEG();
}
void cu_enf_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk8 ();
	QCPP_DONEG();
}
void cu_enf_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk9 ();
	QCPP_DONEG();
}
void cu_enf_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk10 ();
	QCPP_DONEG();
}
void cu_enf_atk7nm ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk7nm ();
	QCPP_DONEG();
}
void cu_enf_atk8nm ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_atk8nm ();
	QCPP_DONEG();
}
void cu_enf_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paina1 ();
	QCPP_DONEG();
}
void cu_enf_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paina2 ();
	QCPP_DONEG();
}
void cu_enf_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paina3 ();
	QCPP_DONEG();
}
void cu_enf_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paina4 ();
	QCPP_DONEG();
}
void cu_enf_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painb1 ();
	QCPP_DONEG();
}
void cu_enf_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painb2 ();
	QCPP_DONEG();
}
void cu_enf_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painb3 ();
	QCPP_DONEG();
}
void cu_enf_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painb4 ();
	QCPP_DONEG();
}
void cu_enf_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painb5 ();
	QCPP_DONEG();
}
void cu_enf_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painc1 ();
	QCPP_DONEG();
}
void cu_enf_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painc2 ();
	QCPP_DONEG();
}
void cu_enf_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painc3 ();
	QCPP_DONEG();
}
void cu_enf_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painc4 ();
	QCPP_DONEG();
}
void cu_enf_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painc5 ();
	QCPP_DONEG();
}
void cu_enf_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painc6 ();
	QCPP_DONEG();
}
void cu_enf_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painc7 ();
	QCPP_DONEG();
}
void cu_enf_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_painc8 ();
	QCPP_DONEG();
}
void cu_enf_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind1 ();
	QCPP_DONEG();
}
void cu_enf_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind2 ();
	QCPP_DONEG();
}
void cu_enf_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind3 ();
	QCPP_DONEG();
}
void cu_enf_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind4 ();
	QCPP_DONEG();
}
void cu_enf_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind5 ();
	QCPP_DONEG();
}
void cu_enf_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind6 ();
	QCPP_DONEG();
}
void cu_enf_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind7 ();
	QCPP_DONEG();
}
void cu_enf_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind8 ();
	QCPP_DONEG();
}
void cu_enf_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind9 ();
	QCPP_DONEG();
}
void cu_enf_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind10 ();
	QCPP_DONEG();
}
void cu_enf_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind11 ();
	QCPP_DONEG();
}
void cu_enf_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind12 ();
	QCPP_DONEG();
}
void cu_enf_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind13 ();
	QCPP_DONEG();
}
void cu_enf_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind14 ();
	QCPP_DONEG();
}
void cu_enf_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind15 ();
	QCPP_DONEG();
}
void cu_enf_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind16 ();
	QCPP_DONEG();
}
void cu_enf_paind17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind17 ();
	QCPP_DONEG();
}
void cu_enf_paind18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind18 ();
	QCPP_DONEG();
}
void cu_enf_paind19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_paind19 ();
	QCPP_DONEG();
}
void cu_enf_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_enf_die1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die1 ();
	QCPP_DONEG();
}
void cu_enf_die2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die2 ();
	QCPP_DONEG();
}
void cu_enf_die3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die3 ();
	QCPP_DONEG();
}
void cu_enf_die4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die4 ();
	QCPP_DONEG();
}
void cu_enf_die5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die5 ();
	QCPP_DONEG();
}
void cu_enf_die6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die6 ();
	QCPP_DONEG();
}
void cu_enf_die7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die7 ();
	QCPP_DONEG();
}
void cu_enf_die8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die8 ();
	QCPP_DONEG();
}
void cu_enf_die9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die9 ();
	QCPP_DONEG();
}
void cu_enf_die10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die10 ();
	QCPP_DONEG();
}
void cu_enf_die11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die11 ();
	QCPP_DONEG();
}
void cu_enf_die12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die12 ();
	QCPP_DONEG();
}
void cu_enf_die13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die13 ();
	QCPP_DONEG();
}
void cu_enf_die14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die14 ();
	QCPP_DONEG();
}
void cu_enf_fdie1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie1 ();
	QCPP_DONEG();
}
void cu_enf_fdie2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie2 ();
	QCPP_DONEG();
}
void cu_enf_fdie3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie3 ();
	QCPP_DONEG();
}
void cu_enf_fdie4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie4 ();
	QCPP_DONEG();
}
void cu_enf_fdie5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie5 ();
	QCPP_DONEG();
}
void cu_enf_fdie6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie6 ();
	QCPP_DONEG();
}
void cu_enf_fdie7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie7 ();
	QCPP_DONEG();
}
void cu_enf_fdie8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie8 ();
	QCPP_DONEG();
}
void cu_enf_fdie9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie9 ();
	QCPP_DONEG();
}
void cu_enf_fdie10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie10 ();
	QCPP_DONEG();
}
void cu_enf_fdie11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_fdie11 ();
	QCPP_DONEG();
}
void cu_enf_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_enf_die ();
	QCPP_DONEG();
}
void cu_monster_enforcer_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_enforcer_spawn ();
	QCPP_DONEG();
}
void cu_monster_enforcer_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_enforcer_spawner ();
	QCPP_DONEG();
}
void cu_monster_enforcer ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_enforcer ();
	QCPP_DONEG();
}
} // namespace qct
