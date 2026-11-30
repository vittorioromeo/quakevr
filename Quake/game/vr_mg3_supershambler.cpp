// vr_mg3_supershambler.cpp -- the game code of QuakeC's vr_mg3_supershambler.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_supershambler.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int velocity_z = 18;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
constexpr int fileexists = 301;
constexpr int remove = 14;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_IsShambler = 8801;
constexpr int MG3_SuperShambler_Available = 8802;
constexpr int supsham_setchildframe = 8803;
constexpr int supsham_removechild = 8804;
constexpr int supsham_z_offset = 8805;
constexpr int supsham_plasma = 8806;
constexpr int supsham_blast1 = 8807;
constexpr int supsham_blast2 = 8808;
constexpr int supsham_attack_check = 8809;
constexpr int supsham_stand1 = 8810;
constexpr int supsham_stand2 = 8811;
constexpr int supsham_stand3 = 8812;
constexpr int supsham_stand4 = 8813;
constexpr int supsham_stand5 = 8814;
constexpr int supsham_stand6 = 8815;
constexpr int supsham_stand7 = 8816;
constexpr int supsham_stand8 = 8817;
constexpr int supsham_stand9 = 8818;
constexpr int supsham_stand10 = 8819;
constexpr int supsham_stand11 = 8820;
constexpr int supsham_stand12 = 8821;
constexpr int supsham_stand13 = 8822;
constexpr int supsham_stand14 = 8823;
constexpr int supsham_stand15 = 8824;
constexpr int supsham_stand16 = 8825;
constexpr int supsham_stand17 = 8826;
constexpr int supsham_walk1 = 8827;
constexpr int supsham_walk2 = 8828;
constexpr int supsham_walk3 = 8829;
constexpr int supsham_walk4 = 8830;
constexpr int supsham_walk5 = 8831;
constexpr int supsham_walk6 = 8832;
constexpr int supsham_walk7 = 8833;
constexpr int supsham_walk8 = 8834;
constexpr int supsham_walk9 = 8835;
constexpr int supsham_walk10 = 8836;
constexpr int supsham_walk11 = 8837;
constexpr int supsham_walk12 = 8838;
constexpr int supsham_run1 = 8839;
constexpr int supsham_run2 = 8840;
constexpr int supsham_run3 = 8841;
constexpr int supsham_run4 = 8842;
constexpr int supsham_run5 = 8843;
constexpr int supsham_run6 = 8844;
constexpr int supsham_smash1 = 8845;
constexpr int supsham_smash2 = 8846;
constexpr int supsham_smash3 = 8847;
constexpr int supsham_smash4 = 8848;
constexpr int supsham_smash5 = 8849;
constexpr int supsham_smash6 = 8850;
constexpr int supsham_smash7 = 8851;
constexpr int supsham_smash8 = 8852;
constexpr int supsham_smash9 = 8853;
constexpr int supsham_smash10 = 8854;
constexpr int supsham_smash11 = 8855;
constexpr int supsham_smash12 = 8856;
constexpr int SupShamClaw = 8857;
constexpr int supsham_swingl1 = 8858;
constexpr int supsham_swingl2 = 8859;
constexpr int supsham_swingl3 = 8860;
constexpr int supsham_swingl4 = 8861;
constexpr int supsham_swingl5 = 8862;
constexpr int supsham_swingl6 = 8863;
constexpr int supsham_swingl7 = 8864;
constexpr int supsham_swingl8 = 8865;
constexpr int supsham_swingl9 = 8866;
constexpr int supsham_swingr1 = 8867;
constexpr int supsham_swingr2 = 8868;
constexpr int supsham_swingr3 = 8869;
constexpr int supsham_swingr4 = 8870;
constexpr int supsham_swingr5 = 8871;
constexpr int supsham_swingr6 = 8872;
constexpr int supsham_swingr7 = 8873;
constexpr int supsham_swingr8 = 8874;
constexpr int supsham_swingr9 = 8875;
constexpr int supsham_melee = 8876;
constexpr int SupCastLightning = 8877;
constexpr int supsham_makechild = 8878;
constexpr int supsham_magic1 = 8879;
constexpr int supsham_magic2 = 8880;
constexpr int supsham_magic3 = 8881;
constexpr int supsham_magic4 = 8882;
constexpr int supsham_magic5 = 8883;
constexpr int supsham_magic4b = 8884;
constexpr int supsham_magic5b = 8885;
constexpr int supsham_magic4c = 8886;
constexpr int supsham_magic5c = 8887;
constexpr int supsham_magic6 = 8888;
constexpr int supsham_magic9 = 8889;
constexpr int supsham_magic10 = 8890;
constexpr int supsham_magic11 = 8891;
constexpr int supsham_magic12 = 8892;
constexpr int supsham_magic_b1 = 8893;
constexpr int supsham_magic_b2 = 8894;
constexpr int supsham_magic_b3 = 8895;
constexpr int supsham_magic_b4 = 8896;
constexpr int supsham_magic_b5 = 8897;
constexpr int supsham_magic_b6 = 8898;
constexpr int supsham_magic_b9 = 8899;
constexpr int supsham_magic_b10 = 8900;
constexpr int supsham_magic_b11 = 8901;
constexpr int supsham_magic_b12 = 8902;
constexpr int supsham_pain1 = 8903;
constexpr int supsham_pain2 = 8904;
constexpr int supsham_pain3 = 8905;
constexpr int supsham_pain4 = 8906;
constexpr int supsham_pain5 = 8907;
constexpr int supsham_pain6 = 8908;
constexpr int supsham_pain = 8909;
constexpr int supsham_cleanup = 8910;
constexpr int supsham_death1 = 8911;
constexpr int supsham_death2 = 8912;
constexpr int supsham_death3 = 8913;
constexpr int supsham_death4 = 8914;
constexpr int supsham_death5 = 8915;
constexpr int supsham_death6 = 8916;
constexpr int supsham_death7 = 8917;
constexpr int supsham_death8 = 8918;
constexpr int supsham_death9 = 8919;
constexpr int supsham_death10 = 8920;
constexpr int supsham_death11 = 8921;
constexpr int supsham_die = 8922;
constexpr int monster_super_shambler_precache = 8923;
constexpr int monster_super_shambler = 8924;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg3_supershambler.qc:52
float VR_IsShambler (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_IsShambler, 3);
	int t1 = I(86383); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == "monster_shambler" || e.classname == "monster_super_shambler";
	t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(53630, "monster_shambler")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(53773, "monster_super_shambler")));
	}
	return QF(t0) || QF(t1);
}

// vr_mg3_supershambler.qc:57
float MG3_SuperShambler_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperShambler_Available, 2);
	float t0;
	// return fileexists("owned/mg3/progs/shambler_blood.mdl") && fileexists("owned/mg3/progs/rogue/plasma.mdl");
	t0 = QBUILTINF(qb::fileexists, QSTR(56464, "owned/mg3/progs/shambler_blood.mdl"));
	if (t0 != 0.0f)
	{
		QBUILTIN(qb::fileexists, QSTR(63097, "owned/mg3/progs/rogue/plasma.mdl"));
	}
	return t0 && F(OFS_RETURN);
}

// vr_mg3_supershambler.qc:67
void supsham_setchildframe (float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_setchildframe, 2);
	const Ent self = game::self ();
	int t1 = I(86383); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.supsham_child && self.supsham_child.owner == self && self.supsham_child.classname == "lightning_child")
	t0 = self->supsham_child.ofs ();
	if (t0)
	{
		t1 = QI(E(self->supsham_child)->owner == G->self);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(self->supsham_child)->classname, QSTR(63098, "lightning_child")));
	}
	if (QF(t0) && QF(t1))
	{
		// self.supsham_child.frame = f;
		Ent (self->supsham_child).set (&qfields::frame, f);
	}
	// };
}

// vr_mg3_supershambler.qc:73
void supsham_removechild ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_removechild, 2);
	const Ent self = game::self ();
	int t1 = I(86383); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.supsham_child && self.supsham_child.owner == self && self.supsham_child.classname == "lightning_child")
	t0 = self->supsham_child.ofs ();
	if (t0)
	{
		t1 = QI(E(self->supsham_child)->owner == G->self);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(self->supsham_child)->classname, QSTR(63098, "lightning_child")));
	}
	if (QF(t0) && QF(t1))
	{
		// remove(self.supsham_child);
		QBUILTIN(qb::remove, self->supsham_child.bits ());
	}
	// self.supsham_child = world;
	self.set (&qfields::supsham_child, G->world);
	// };
}

// vr_mg3_supershambler.qc:81
float supsham_z_offset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_z_offset, 2);
	const Ent self = game::self ();
	float z, t1;
	glm::vec3 at;
	// vector at = VR_AI_Origin(self.enemy);
	at = qc::VR_AI_Origin(QI(self->enemy.bits ()));
	// float z = at_z - self.origin_z;
	z = at.z - self->origin.z;
	// if(z > 30)
	if (z > 30.0f)
	{
		// return 100 + crandom() * 50;
		t1 = qc::crandom() * 50.0f;
		return 100.0f + t1;
	}
	// if(z < -30)
	if (z < -30.0f)
	{
		// return -100 + crandom() * 50;
		t1 = qc::crandom() * 50.0f;
		return -100.0f + t1;
	}
	// z = vlen(at - self.origin);
	z = qbi::vlen(at - self->origin);
	// if(z > 300)
	if (z > 300.0f)
	{
		// return 50 + crandom() * 25;
		t1 = qc::crandom() * 25.0f;
		return 50.0f + t1;
	}
	// if(z < 150)
	if (z < 150.0f)
	{
		// return -50 + crandom() * 25;
		t1 = qc::crandom() * 25.0f;
		return -50.0f + t1;
	}
	// return 0;
	return 0.0f;
}

// vr_mg3_supershambler.qc:98
void supsham_plasma (glm::vec3 org, glm::vec3 vec, float speed, float up)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_plasma, 3);
	int m, t0;
	// entity m = launch_spike(org, vec);
	m = qc::launch_spike(org, vec);
	// m.classname = "knightspike";
	Ent (m).set (&qfields::classname, game::Str (QSTR(55222, "knightspike")));
	// setmodel(m, "owned/mg3/progs/rogue/plasma.mdl");
	QBUILTIN(qb::setmodel, m, QSTR(63097, "owned/mg3/progs/rogue/plasma.mdl"));
	// m.avelocity = '300 300 300';
	Ent (m).set (&qfields::avelocity, glm::vec3(300.0f, 300.0f, 300.0f));
	// m.avelocity_x = m.avelocity_x * crandom();
	t0 = QI(E(m)->avelocity.x);
	t0 = QI(QF(t0) * qc::crandom());
	QSETF(m, fld::avelocity, 405751, QF(t0));
	// m.avelocity_y = m.avelocity_y * crandom();
	t0 = QI(E(m)->avelocity.y);
	t0 = QI(QF(t0) * qc::crandom());
	QSETF(m, fld::avelocity_y, 405756, QF(t0));
	// m.avelocity_z = m.avelocity_z * crandom();
	t0 = QI(E(m)->avelocity.z);
	t0 = QI(QF(t0) * qc::crandom());
	QSETF(m, fld::avelocity_z, 405761, QF(t0));
	// m.movetype = MOVETYPE_TOSS;
	Ent (m).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setsize(m, VEC_ORIGIN, VEC_ORIGIN);
	QBUILTIN(qb::setsize, m, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// m.velocity = vec * speed;
	Ent (m).set (&qfields::velocity, vec * speed);
	// m.velocity_z = up + supsham_z_offset();
	t0 = QI(up + qc::supsham_z_offset());
	QSETF(m, fld::velocity_z, 405774, QF(t0));
	// mg3_supsham_plasma = mg3_supsham_plasma + 1;
	G->mg3_supsham_plasma = G->mg3_supsham_plasma + 1.0f;
	// };
}

// vr_mg3_supershambler.qc:115
void supsham_blast1 (glm::vec3 posOffset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_blast1, 3);
	const Ent self = game::self ();
	float t3 = F(86383); // (read before written on a path: the VM's slot)
	float a;
	int t0;
	glm::vec3 offang, org, vec, v0;
	// if(!self.enemy || !VR_AI_ShotReady(self.origin)) return;
	t0 = QI(QCPP_ENOT(self->enemy));
	if (!t0)
	{
		t3 = !qc::VR_AI_ShotReady(self->origin);
	}
	if (QF(t0) || t3)
	{
		return;
	}
	// float a = -5;
	a = -5.0f;
	// while(a <= 5)
	for (;;)
	{
		frame.loop (2);
		if (!(a <= 5.0f)) break;
		// vector offang = vectoangles(VR_AI_Origin(self.enemy) - self.origin);
		QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
		offang = QBUILTINV(qb::vectoangles, QV(OFS_RETURN) - self->origin);
		// offang_y = offang_y + a * 5;
		offang.y = offang.y + (a * 5.0f);
		// makevectors(offang);
		QBUILTIN(qb::makevectors, offang);
		// vector org = self.origin + self.mins + self.size * 0.5 + v_forward * 20 + posOffset;
		v0 = self->origin + self->mins;
		v0 = v0 + (self->size * 0.5f);
		org = (v0 + (G->v_forward * 20.0f)) + posOffset;
		// vector vec = normalize(v_forward);
		vec = qbi::normalize(G->v_forward);
		// vec_z = 0 - vec_z + (random() - 0.5) * 0.1;
		t0 = QI(0.0f - vec.z);
		t3 = qbi::random() - 0.5f;
		vec.z = QF(t0) + (t3 * 0.100000001f);
		// supsham_plasma(org, vec, crandom() * 100 + 400, 125 + crandom() * 50);
		t0 = QI(qc::crandom() * 100.0f);
		t0 = QI(QF(t0) + 400.0f);
		t3 = qc::crandom() * 50.0f;
		qc::supsham_plasma(org, vec, QF(t0), 125.0f + t3);
		// a++;
		a = a + 1.0f;
	}
	// }
	// sound(self, CHAN_WEAPON, "zombie/z_shot1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55618, "zombie/z_shot1.wav"), 1.0f, G->TRUE_);
	// };
}

// vr_mg3_supershambler.qc:134
void supsham_blast2 (glm::vec3 posOffset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_blast2, 3);
	const Ent self = game::self ();
	float t3 = F(86383); // (read before written on a path: the VM's slot)
	float x, y;
	int t0;
	glm::vec3 offang, org, v0;
	// if(!self.enemy || !VR_AI_ShotReady(self.origin)) return;
	t0 = QI(QCPP_ENOT(self->enemy));
	if (!t0)
	{
		t3 = !qc::VR_AI_ShotReady(self->origin);
	}
	if (QF(t0) || t3)
	{
		return;
	}
	// float x = -1;
	x = -1.0f;
	// while(x < 2)
	for (;;)
	{
		frame.loop (2);
		if (!(x < 2.0f)) break;
		// float y = -1;
		y = -1.0f;
		// while(y < 2)
		for (;;)
		{
			frame.loop (2);
			if (!(y < 2.0f)) break;
			// vector offang = vectoangles(VR_AI_Origin(self.enemy) - self.origin);
			QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
			offang = QBUILTINV(qb::vectoangles, QV(OFS_RETURN) - self->origin);
			// offang_y = offang_y + x * (12 + crandom() * 4);
			t0 = QI(qc::crandom() * 4.0f);
			offang.y = offang.y + (x * (12.0f + QF(t0)));
			// offang_x = offang_x + y * (12 + crandom() * 4);
			t0 = QI(qc::crandom() * 4.0f);
			offang.x = offang.x + (y * (12.0f + QF(t0)));
			// makevectors(offang);
			QBUILTIN(qb::makevectors, offang);
			// vector org = self.origin + self.mins + self.size * 0.5 + v_forward * 20 + posOffset;
			v0 = self->origin + self->mins;
			v0 = v0 + (self->size * 0.5f);
			org = (v0 + (G->v_forward * 20.0f)) + posOffset;
			// supsham_plasma(org, normalize(v_forward), crandom() * 100 + 500, 100 + crandom() * 50);
			v0 = qbi::normalize(G->v_forward);
			t0 = QI(qc::crandom() * 100.0f);
			t0 = QI(QF(t0) + 500.0f);
			t3 = qc::crandom() * 50.0f;
			qc::supsham_plasma(org, v0, QF(t0), 100.0f + t3);
			// y++;
			y = y + 1.0f;
		}
		// }
		// x++;
		x = x + 1.0f;
	}
	// }
	// };
}

// vr_mg3_supershambler.qc:156
float supsham_attack_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_attack_check, 1);
	const Ent self = game::self ();
	float cap, t0;
	// float cap = 3 + floor(random() * 2 + 0.5);
	t0 = qbi::random() * 2.0f;
	cap = 3.0f + qbi::floor(t0 + 0.5f);
	// if(MG3_BloodyNightmare())
	t0 = qc::MG3_BloodyNightmare() != 0.0f;
	if (QI(t0))
	{
		// cap = cap - 1;
		cap = cap - 1.0f;
	}
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// return self.count > cap;
	return self->count > cap;
}

// vr_mg3_supershambler.qc:164
void supsham_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand1, 2);
	// void() supsham_stand1 = [$stand1, supsham_stand2] {ai_stand();};
	QCPP_STATE(0.0f, G->supsham_stand2);
	QCPP_CALL(405915, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:165
void supsham_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand2, 2);
	// void() supsham_stand2 = [$stand2, supsham_stand3] {ai_stand();};
	QCPP_STATE(1.0f, G->supsham_stand3);
	QCPP_CALL(405918, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:166
void supsham_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand3, 2);
	// void() supsham_stand3 = [$stand3, supsham_stand4] {ai_stand();};
	QCPP_STATE(2.0f, G->supsham_stand4);
	QCPP_CALL(405921, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:167
void supsham_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand4, 2);
	// void() supsham_stand4 = [$stand4, supsham_stand5] {ai_stand();};
	QCPP_STATE(3.0f, G->supsham_stand5);
	QCPP_CALL(405924, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:168
void supsham_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand5, 2);
	// void() supsham_stand5 = [$stand5, supsham_stand6] {ai_stand();};
	QCPP_STATE(4.0f, G->supsham_stand6);
	QCPP_CALL(405927, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:169
void supsham_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand6, 2);
	// void() supsham_stand6 = [$stand6, supsham_stand7] {ai_stand();};
	QCPP_STATE(5.0f, G->supsham_stand7);
	QCPP_CALL(405930, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:170
void supsham_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand7, 2);
	// void() supsham_stand7 = [$stand7, supsham_stand8] {ai_stand();};
	QCPP_STATE(6.0f, G->supsham_stand8);
	QCPP_CALL(405933, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:171
void supsham_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand8, 2);
	// void() supsham_stand8 = [$stand8, supsham_stand9] {ai_stand();};
	QCPP_STATE(7.0f, G->supsham_stand9);
	QCPP_CALL(405936, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:172
void supsham_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand9, 2);
	// void() supsham_stand9 = [$stand9, supsham_stand10] {ai_stand();};
	QCPP_STATE(8.0f, G->supsham_stand10);
	QCPP_CALL(405939, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:173
void supsham_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand10, 2);
	// void() supsham_stand10 = [$stand10, supsham_stand11] {ai_stand();};
	QCPP_STATE(9.0f, G->supsham_stand11);
	QCPP_CALL(405942, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:174
void supsham_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand11, 2);
	// void() supsham_stand11 = [$stand11, supsham_stand12] {ai_stand();};
	QCPP_STATE(10.0f, G->supsham_stand12);
	QCPP_CALL(405945, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:175
void supsham_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand12, 2);
	// void() supsham_stand12 = [$stand12, supsham_stand13] {ai_stand();};
	QCPP_STATE(11.0f, G->supsham_stand13);
	QCPP_CALL(405948, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:176
void supsham_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand13, 2);
	// void() supsham_stand13 = [$stand13, supsham_stand14] {ai_stand();};
	QCPP_STATE(12.0f, G->supsham_stand14);
	QCPP_CALL(405951, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:177
void supsham_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand14, 2);
	// void() supsham_stand14 = [$stand14, supsham_stand15] {ai_stand();};
	QCPP_STATE(13.0f, G->supsham_stand15);
	QCPP_CALL(405954, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:178
void supsham_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand15, 2);
	// void() supsham_stand15 = [$stand15, supsham_stand16] {ai_stand();};
	QCPP_STATE(14.0f, G->supsham_stand16);
	QCPP_CALL(405957, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:179
void supsham_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand16, 2);
	// void() supsham_stand16 = [$stand16, supsham_stand17] {ai_stand();};
	QCPP_STATE(15.0f, G->supsham_stand17);
	QCPP_CALL(405960, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:180
void supsham_stand17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_stand17, 2);
	// void() supsham_stand17 = [$stand17, supsham_stand1] {ai_stand();};
	QCPP_STATE(16.0f, G->supsham_stand1);
	QCPP_CALL(405963, 0, qct::ai_stand);
}

// vr_mg3_supershambler.qc:182
void supsham_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk1, 3);
	// void() supsham_walk1 = [$walk1, supsham_walk2] {ai_walk(10);};
	QCPP_STATE(17.0f, G->supsham_walk2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(405967, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:183
void supsham_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk2, 3);
	// void() supsham_walk2 = [$walk2, supsham_walk3] {ai_walk(9);};
	QCPP_STATE(18.0f, G->supsham_walk3);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(405971, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:184
void supsham_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk3, 3);
	// void() supsham_walk3 = [$walk3, supsham_walk4] {ai_walk(9);};
	QCPP_STATE(19.0f, G->supsham_walk4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(405975, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:185
void supsham_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk4, 3);
	// void() supsham_walk4 = [$walk4, supsham_walk5] {ai_walk(5);};
	QCPP_STATE(20.0f, G->supsham_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(405979, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:186
void supsham_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk5, 3);
	// void() supsham_walk5 = [$walk5, supsham_walk6] {ai_walk(6);};
	QCPP_STATE(21.0f, G->supsham_walk6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(405983, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:187
void supsham_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk6, 3);
	// void() supsham_walk6 = [$walk6, supsham_walk7] {ai_walk(12);};
	QCPP_STATE(22.0f, G->supsham_walk7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(405987, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:188
void supsham_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk7, 3);
	// void() supsham_walk7 = [$walk7, supsham_walk8] {ai_walk(8);};
	QCPP_STATE(23.0f, G->supsham_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(405991, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:189
void supsham_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk8, 3);
	// void() supsham_walk8 = [$walk8, supsham_walk9] {ai_walk(3);};
	QCPP_STATE(24.0f, G->supsham_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(405995, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:190
void supsham_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk9, 3);
	// void() supsham_walk9 = [$walk9, supsham_walk10] {ai_walk(13);};
	QCPP_STATE(25.0f, G->supsham_walk10);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(405999, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:191
void supsham_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk10, 3);
	// void() supsham_walk10 = [$walk10, supsham_walk11] {ai_walk(9);};
	QCPP_STATE(26.0f, G->supsham_walk11);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(406003, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:192
void supsham_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk11, 3);
	// void() supsham_walk11 = [$walk11, supsham_walk12] {ai_walk(7);};
	QCPP_STATE(27.0f, G->supsham_walk12);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(406007, 1, qct::ai_walk);
}

// vr_mg3_supershambler.qc:193
void supsham_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_walk12, 3);
	bool t0;
	// void() supsham_walk12 = [$walk12, supsham_walk1]
	QCPP_STATE(28.0f, G->supsham_walk1);
	// ai_walk(7);
	qc::ai_walk(7.0f);
	// if(random() > 0.8)
	t0 = qbi::random() > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shambler/sidle.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55600, "shambler/sidle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// vr_mg3_supershambler.qc:200
void supsham_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_run1, 2);
	// void() supsham_run1 = [$run1, supsham_run2] {supsham_removechild(); ai_run(20);};
	QCPP_STATE(29.0f, G->supsham_run2);
	QCPP_CALL(406023, 0, qct::supsham_removechild);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(406025, 1, qct::ai_run);
}

// vr_mg3_supershambler.qc:201
void supsham_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_run2, 3);
	// void() supsham_run2 = [$run2, supsham_run3] {ai_run(24);};
	QCPP_STATE(30.0f, G->supsham_run3);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(406029, 1, qct::ai_run);
}

// vr_mg3_supershambler.qc:202
void supsham_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_run3, 3);
	// void() supsham_run3 = [$run3, supsham_run4] {ai_run(20);};
	QCPP_STATE(31.0f, G->supsham_run4);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(406033, 1, qct::ai_run);
}

// vr_mg3_supershambler.qc:203
void supsham_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_run4, 3);
	// void() supsham_run4 = [$run4, supsham_run5] {ai_run(20);};
	QCPP_STATE(32.0f, G->supsham_run5);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(406037, 1, qct::ai_run);
}

// vr_mg3_supershambler.qc:204
void supsham_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_run5, 3);
	// void() supsham_run5 = [$run5, supsham_run6] {ai_run(24);};
	QCPP_STATE(33.0f, G->supsham_run6);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(406041, 1, qct::ai_run);
}

// vr_mg3_supershambler.qc:205
void supsham_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_run6, 3);
	bool t0;
	// void() supsham_run6 = [$run6, supsham_run1]
	QCPP_STATE(34.0f, G->supsham_run1);
	// ai_run(20);
	qc::ai_run(20.0f);
	// if(random() > 0.8)
	t0 = qbi::random() > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shambler/sidle.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55600, "shambler/sidle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// vr_mg3_supershambler.qc:212
void supsham_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash1, 7);
	// void() supsham_smash1 = [$smash1, supsham_smash2]
	QCPP_STATE(35.0f, G->supsham_smash2);
	// sound(self, CHAN_VOICE, "shambler/melee1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55601, "shambler/melee1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(406062, 5, qct::sound);
	// ai_charge(2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(406064, 1, qct::ai_charge);
	// };
}

// vr_mg3_supershambler.qc:217
void supsham_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash2, 3);
	// void() supsham_smash2 = [$smash2, supsham_smash3] {ai_charge(6);};
	QCPP_STATE(36.0f, G->supsham_smash3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(406068, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:218
void supsham_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash3, 3);
	// void() supsham_smash3 = [$smash3, supsham_smash4] {ai_charge(6);};
	QCPP_STATE(37.0f, G->supsham_smash4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(406072, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:219
void supsham_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash4, 3);
	// void() supsham_smash4 = [$smash4, supsham_smash5] {ai_charge(5);};
	QCPP_STATE(38.0f, G->supsham_smash5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(406076, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:220
void supsham_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash5, 3);
	// void() supsham_smash5 = [$smash5, supsham_smash6] {ai_charge(4);};
	QCPP_STATE(39.0f, G->supsham_smash6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(406080, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:221
void supsham_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash6, 3);
	// void() supsham_smash6 = [$smash6, supsham_smash7] {ai_charge(1);};
	QCPP_STATE(40.0f, G->supsham_smash7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(406084, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:222
void supsham_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash7, 3);
	// void() supsham_smash7 = [$smash7, supsham_smash8] {ai_charge(0);};
	QCPP_STATE(41.0f, G->supsham_smash8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(406088, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:223
void supsham_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash8, 3);
	// void() supsham_smash8 = [$smash8, supsham_smash9] {ai_charge(0);};
	QCPP_STATE(42.0f, G->supsham_smash9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(406092, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:224
void supsham_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash9, 3);
	// void() supsham_smash9 = [$smash9, supsham_smash10] {ai_charge(0);};
	QCPP_STATE(43.0f, G->supsham_smash10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(406096, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:225
void supsham_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash10, 3);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// void() supsham_smash10 = [$smash10, supsham_smash11]
	QCPP_STATE(44.0f, G->supsham_smash11);
	// supsham_blast1('0 0 0');
	qc::supsham_blast1(glm::vec3(0.0f, 0.0f, 0.0f));
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		return;
	}
	// ai_charge(0);
	qc::ai_charge(0.0f);
	// vector delta = self.enemy.origin - self.origin;
	delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, TRUE))
	t0 = QI(qc::VR_MeleeBlow_Near(100.0f, G->cVR_OffHand, G->TRUE_));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		return;
	}
	// float ldmg = (random() + random() + random()) * 40;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ldmg = QF(t0) * 40.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ldmg);
	// sound(self, CHAN_VOICE, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55603, "shambler/smack.wav"), 1.0f, G->TRUE_);
	// SpawnMeatSpray(self.origin + v_forward * 16, crandom() * 100 * v_right);
	v0 = E(G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI(qc::crandom() * 100.0f);
	qc::SpawnMeatSpray(v0, QF(t0) * G->v_right);
	// SpawnMeatSpray(self.origin + v_forward * 16, crandom() * 100 * v_right);
	v0 = E(G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI(qc::crandom() * 100.0f);
	qc::SpawnMeatSpray(v0, QF(t0) * G->v_right);
	// };
}

// vr_mg3_supershambler.qc:240
void supsham_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash11, 3);
	// void() supsham_smash11 = [$smash11, supsham_smash12] {ai_charge(5);};
	QCPP_STATE(45.0f, G->supsham_smash12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(406156, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:241
void supsham_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_smash12, 3);
	const Ent self = game::self ();
	float t0;
	// void() supsham_smash12 = [$smash12, supsham_run1]
	QCPP_STATE(46.0f, G->supsham_run1);
	// ai_charge(4);
	qc::ai_charge(4.0f);
	// if(supsham_attack_check())
	t0 = qc::supsham_attack_check() != 0.0f;
	if (QI(t0))
	{
		// self.think = supsham_magic1;
		self.set (&qfields::think, G->supsham_magic1);
	}
	// };
}

// vr_mg3_supershambler.qc:249
void SupShamClaw (float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SupShamClaw, 2);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		return;
	}
	// ai_charge(10);
	qc::ai_charge(10.0f);
	// vector delta = self.enemy.origin - self.origin;
	delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, TRUE, FALSE))
	t0 = QI(qc::VR_MeleeBlow_Near(100.0f, G->TRUE_, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// float ldmg = (random() + random() + random()) * 20;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ldmg = QF(t0) * 20.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ldmg);
	// sound(self, CHAN_VOICE, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55603, "shambler/smack.wav"), 1.0f, G->TRUE_);
	// if(side)
	if (side != 0.0f)
	{
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// SpawnMeatSpray(self.origin + v_forward * 16, side * v_right);
		v0 = E(G->self)->origin + (G->v_forward * 16.0f);
		qc::SpawnMeatSpray(v0, side * G->v_right);
	}
	// };
}

// vr_mg3_supershambler.qc:266
void supsham_swingl1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingl1, 7);
	// void() supsham_swingl1 = [$swingl1, supsham_swingl2]
	QCPP_STATE(56.0f, G->supsham_swingl2);
	// sound(self, CHAN_VOICE, "shambler/melee2.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55602, "shambler/melee2.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(406219, 5, qct::sound);
	// ai_charge(5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(406221, 1, qct::ai_charge);
	// };
}

// vr_mg3_supershambler.qc:271
void supsham_swingl2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingl2, 3);
	// void() supsham_swingl2 = [$swingl2, supsham_swingl3] {ai_charge(3);};
	QCPP_STATE(57.0f, G->supsham_swingl3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(406225, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:272
void supsham_swingl3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingl3, 3);
	// void() supsham_swingl3 = [$swingl3, supsham_swingl4] {ai_charge(7);};
	QCPP_STATE(58.0f, G->supsham_swingl4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(406229, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:273
void supsham_swingl4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingl4, 3);
	// void() supsham_swingl4 = [$swingl4, supsham_swingl5] {ai_charge(3);};
	QCPP_STATE(59.0f, G->supsham_swingl5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(406233, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:274
void supsham_swingl5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingl5, 3);
	// void() supsham_swingl5 = [$swingl5, supsham_swingl6] {ai_charge(7);};
	QCPP_STATE(60.0f, G->supsham_swingl6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(406237, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:275
void supsham_swingl6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingl6, 3);
	// void() supsham_swingl6 = [$swingl6, supsham_swingl7] {ai_charge(9);};
	QCPP_STATE(61.0f, G->supsham_swingl7);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(406241, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:276
void supsham_swingl7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingl7, 3);
	// void() supsham_swingl7 = [$swingl7, supsham_swingl8]
	QCPP_STATE(62.0f, G->supsham_swingl8);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// supsham_blast2(v_right * 16 + '0 0 32');
	qc::supsham_blast2((G->v_right * 16.0f) + glm::vec3(0.0f, 0.0f, 32.0f));
	// ai_charge(5);
	qc::ai_charge(5.0f);
	// SupShamClaw(250);
	qc::SupShamClaw(250.0f);
	// };
}

// vr_mg3_supershambler.qc:283
void supsham_swingl8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingl8, 3);
	// void() supsham_swingl8 = [$swingl8, supsham_swingl9] {ai_charge(4);};
	QCPP_STATE(63.0f, G->supsham_swingl9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(406256, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:284
void supsham_swingl9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingl9, 3);
	const Ent self = game::self ();
	float t0;
	// void() supsham_swingl9 = [$swingl9, supsham_run1]
	QCPP_STATE(64.0f, G->supsham_run1);
	// ai_charge(8);
	qc::ai_charge(8.0f);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// if(supsham_attack_check())
	t0 = qc::supsham_attack_check() != 0.0f;
	if (QI(t0))
	{
		// self.think = supsham_magic1;
		self.set (&qfields::think, G->supsham_magic1);
		// };
		return;
	}
	// else if(random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// self.think = supsham_swingr1;
		self.set (&qfields::think, G->supsham_swingr1);
	}
	// };
}

// vr_mg3_supershambler.qc:294
void supsham_swingr1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingr1, 7);
	// void() supsham_swingr1 = [$swingr1, supsham_swingr2]
	QCPP_STATE(47.0f, G->supsham_swingr2);
	// sound(self, CHAN_VOICE, "shambler/melee1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55601, "shambler/melee1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(406281, 5, qct::sound);
	// ai_charge(1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(406283, 1, qct::ai_charge);
	// };
}

// vr_mg3_supershambler.qc:299
void supsham_swingr2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingr2, 3);
	// void() supsham_swingr2 = [$swingr2, supsham_swingr3] {ai_charge(8);};
	QCPP_STATE(48.0f, G->supsham_swingr3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(406287, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:300
void supsham_swingr3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingr3, 3);
	// void() supsham_swingr3 = [$swingr3, supsham_swingr4] {ai_charge(14);};
	QCPP_STATE(49.0f, G->supsham_swingr4);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(406291, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:301
void supsham_swingr4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingr4, 3);
	// void() supsham_swingr4 = [$swingr4, supsham_swingr5] {ai_charge(7);};
	QCPP_STATE(50.0f, G->supsham_swingr5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(406295, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:302
void supsham_swingr5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingr5, 3);
	// void() supsham_swingr5 = [$swingr5, supsham_swingr6] {ai_charge(3);};
	QCPP_STATE(51.0f, G->supsham_swingr6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(406299, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:303
void supsham_swingr6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingr6, 3);
	// void() supsham_swingr6 = [$swingr6, supsham_swingr7] {ai_charge(6);};
	QCPP_STATE(52.0f, G->supsham_swingr7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(406303, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:304
void supsham_swingr7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingr7, 3);
	// void() supsham_swingr7 = [$swingr7, supsham_swingr8]
	QCPP_STATE(53.0f, G->supsham_swingr8);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// supsham_blast2(v_right * -16 + '0 0 32');
	qc::supsham_blast2((G->v_right * -16.0f) + glm::vec3(0.0f, 0.0f, 32.0f));
	// ai_charge(6);
	qc::ai_charge(6.0f);
	// SupShamClaw(-250);
	qc::SupShamClaw(-250.0f);
	// };
}

// vr_mg3_supershambler.qc:311
void supsham_swingr8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingr8, 3);
	// void() supsham_swingr8 = [$swingr8, supsham_swingr9] {ai_charge(3);};
	QCPP_STATE(54.0f, G->supsham_swingr9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(406318, 1, qct::ai_charge);
}

// vr_mg3_supershambler.qc:312
void supsham_swingr9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_swingr9, 3);
	const Ent self = game::self ();
	float t0;
	// void() supsham_swingr9 = [$swingr9, supsham_run1]
	QCPP_STATE(55.0f, G->supsham_run1);
	// ai_charge(1);
	qc::ai_charge(1.0f);
	// ai_charge(10);
	qc::ai_charge(10.0f);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// if(supsham_attack_check())
	t0 = qc::supsham_attack_check() != 0.0f;
	if (QI(t0))
	{
		// self.think = supsham_magic1;
		self.set (&qfields::think, G->supsham_magic1);
		// };
		return;
	}
	// else if(random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// self.think = supsham_swingl1;
		self.set (&qfields::think, G->supsham_swingl1);
	}
	// };
}

// vr_mg3_supershambler.qc:328
void supsham_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_melee, 3);
	const Ent self = game::self ();
	float t1 = F(86383); // (read before written on a path: the VM's slot)
	float dist, chance, t0;
	glm::vec3 vec, v0;
	// vector vec = self.origin - VR_AI_Origin(self.enemy);
	v0 = self->origin;
	vec = v0 - qc::VR_AI_Origin(QI(self->enemy.bits ()));
	// float dist = vlen(vec);
	dist = qbi::vlen(vec);
	// if(dist < 110)
	if (dist < 110.0f)
	{
		// if(random() < 0.8)
		t0 = qbi::random() < 0.800000012f;
		if (QI(t0))
		{
			// supsham_smash1();
			qc::supsham_smash1();
			// else if(random() < 0.5)
			goto s406395;
		}
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// supsham_swingl1();
			qc::supsham_swingl1();
			// else
			goto s406395;
		}
		// supsham_swingr1();
		qc::supsham_swingr1();
		// };
		return;
	}
	// else if(dist < 200 || self.wait > time)
	t0 = dist < 200.0f;
	if (!QI(t0))
	{
		t1 = self->wait > G->time;
	}
	if (t0 || t1)
	{
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, self->angles);
		// float chance = v_right * normalize(vec);
		QSETV(OFS_RETURN, qbi::normalize(vec));
		chance = qdot(G->v_right, QV(OFS_RETURN));
		// if(chance < 0.45)
		if (chance < 0.449999988f)
		{
			// supsham_swingr1();
			qc::supsham_swingr1();
			// else if(chance < 0.9)
			goto s406395;
		}
		if (chance < 0.899999976f)
		{
			// supsham_swingl1();
			qc::supsham_swingl1();
			// else
			goto s406395;
		}
		// supsham_smash1();
		qc::supsham_smash1();
		// };
		return;
	}
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// if(random() > 0.4)
	t0 = qbi::random() > 0.400000006f;
	if (QI(t0))
	{
		// supsham_magic1();
		qc::supsham_magic1();
		// self.wait = time + 5;
		self.set (&qfields::wait, G->time + 5.0f);
		// };
		return;
	}
	// supsham_magic_b1();
	qc::supsham_magic_b1();
	// self.wait = time + 3;
	self.set (&qfields::wait, G->time + 3.0f);
	// };
s406395:
}

// vr_mg3_supershambler.qc:369
void SupCastLightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SupCastLightning, 5);
	float dist;
	glm::vec3 org, dir, v0;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// ai_face();
	qc::ai_face();
	// vector org = self.origin + '0 0 40';
	org = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 40.0f);
	// vector dir = VR_AI_Origin(self.enemy) + '0 0 16' - org;
	v0 = qc::VR_AI_Origin(QI(E(G->self)->enemy.bits ())) + glm::vec3(0.0f, 0.0f, 16.0f);
	dir = v0 - org;
	// float dist = max(600, min(vlen(dir), 1000));
	F(OFS_RETURN) = qbi::min_(qbi::vlen(dir), 1000.0f);
	dist = qbi::max_(600.0f, F(OFS_RETURN));
	// self.frags = self.frags + 1; // (upstream: its casts counted on .frags)
	game::self ().set (&qfields::frags, E(G->self)->frags + 1.0f);
	// mg3_supsham_bolts = mg3_supsham_bolts + 1;
	G->mg3_supsham_bolts = G->mg3_supsham_bolts + 1.0f;
	// VR_AI_Lightning(org, normalize(dir), dist, TE_LIGHTNING1, 10);
	QSETV(OFS_RETURN, qbi::normalize(dir));
	qc::VR_AI_Lightning(org, QV(OFS_RETURN), dist, G->AID_LAVA_NAILS_, 10.0f);
	// };
}

// vr_mg3_supershambler.qc:382
void supsham_makechild (float xLife)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_makechild, 5);
	const Ent self = game::self ();
	int o;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// ai_face();
	qc::ai_face();
	// supsham_removechild();
	qc::supsham_removechild();
	// entity o = spawn();
	o = QBUILTINI(qb::spawn);
	// self.supsham_child = o;
	self.set (&qfields::supsham_child, Ent (o));
	// o.owner = self;
	Ent (o).set (&qfields::owner, G->self);
	// o.classname = "lightning_child";
	Ent (o).set (&qfields::classname, game::Str (QSTR(63098, "lightning_child")));
	// setmodel(o, "progs/s_light.mdl");
	QBUILTIN(qb::setmodel, o, QSTR(55594, "progs/s_light.mdl"));
	// setorigin(o, self.origin);
	QBUILTIN(qb::setorigin, o, self->origin);
	// o.angles = self.angles;
	Ent (o).set (&qfields::angles, self->angles);
	// o.nextthink = time + xLife;
	Ent (o).set (&qfields::nextthink, G->time + xLife);
	// o.think = SUB_Remove;
	Ent (o).set (&qfields::think, G->SUB_Remove);
	// };
}

// vr_mg3_supershambler.qc:397
void supsham_magic1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic1, 2);
	const Ent self = game::self ();
	// void() supsham_magic1 = [$magic1, supsham_magic2]
	QCPP_STATE(65.0f, G->supsham_magic2);
	// ai_face();
	qc::ai_face();
	// sound(self, CHAN_WEAPON, "shambler/sattck1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55596, "shambler/sattck1.wav"), 1.0f, G->TRUE_);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// };
}

// vr_mg3_supershambler.qc:403
void supsham_magic2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic2, 2);
	// void() supsham_magic2 = [$magic2, supsham_magic3] {ai_face();};
	QCPP_STATE(66.0f, G->supsham_magic3);
	QCPP_CALL(406471, 0, qct::ai_face);
}

// vr_mg3_supershambler.qc:404
void supsham_magic3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic3, 2);
	const Ent self = game::self ();
	// void() supsham_magic3 = [$magic3, supsham_magic4] {ai_face(); self.nextthink = self.nextthink + 0.2; supsham_makechild(1.4);};
	QCPP_STATE(67.0f, G->supsham_magic4);
	qc::ai_face();
	self.set (&qfields::nextthink, self->nextthink + 0.200000003f);
	qc::supsham_makechild(1.39999998f);
}

// vr_mg3_supershambler.qc:405
void supsham_magic4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic4, 7);
	const Ent self = game::self ();
	// void() supsham_magic4 = [$magic4, supsham_magic5] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(1);};
	QCPP_STATE(68.0f, G->supsham_magic5);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	qc::supsham_setchildframe(1.0f);
}

// vr_mg3_supershambler.qc:406
void supsham_magic5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic5, 7);
	const Ent self = game::self ();
	// void() supsham_magic5 = [$magic5, supsham_magic4b] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(2);};
	QCPP_STATE(69.0f, G->supsham_magic4b);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	qc::supsham_setchildframe(2.0f);
}

// vr_mg3_supershambler.qc:407
void supsham_magic4b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic4b, 7);
	const Ent self = game::self ();
	// void() supsham_magic4b = [$magic4, supsham_magic5b] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(3);};
	QCPP_STATE(68.0f, G->supsham_magic5b);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	qc::supsham_setchildframe(3.0f);
}

// vr_mg3_supershambler.qc:408
void supsham_magic5b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic5b, 7);
	const Ent self = game::self ();
	// void() supsham_magic5b = [$magic5, supsham_magic4c] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(2);};
	QCPP_STATE(69.0f, G->supsham_magic4c);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	qc::supsham_setchildframe(2.0f);
}

// vr_mg3_supershambler.qc:409
void supsham_magic4c ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic4c, 7);
	const Ent self = game::self ();
	// void() supsham_magic4c = [$magic4, supsham_magic5c] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(1);};
	QCPP_STATE(68.0f, G->supsham_magic5c);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	qc::supsham_setchildframe(1.0f);
}

// vr_mg3_supershambler.qc:410
void supsham_magic5c ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic5c, 7);
	const Ent self = game::self ();
	// void() supsham_magic5c = [$magic5, supsham_magic6] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(2);};
	QCPP_STATE(69.0f, G->supsham_magic6);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	qc::supsham_setchildframe(2.0f);
}

// vr_mg3_supershambler.qc:411
void supsham_magic6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic6, 2);
	// void() supsham_magic6 = [$magic6, supsham_magic9]
	QCPP_STATE(70.0f, G->supsham_magic9);
	// supsham_removechild();
	QCPP_CALL(406531, 0, qct::supsham_removechild);
	// SupCastLightning();
	QCPP_CALL(406532, 0, qct::SupCastLightning);
	// sound(self, CHAN_WEAPON, "shambler/sboom.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55597, "shambler/sboom.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(406538, 5, qct::sound);
	// };
}

// vr_mg3_supershambler.qc:417
void supsham_magic9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic9, 2);
	// void() supsham_magic9 = [$magic9, supsham_magic10] {SupCastLightning();};
	QCPP_STATE(73.0f, G->supsham_magic10);
	QCPP_CALL(406541, 0, qct::SupCastLightning);
}

// vr_mg3_supershambler.qc:418
void supsham_magic10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic10, 2);
	// void() supsham_magic10 = [$magic10, supsham_magic11] {SupCastLightning();};
	QCPP_STATE(74.0f, G->supsham_magic11);
	QCPP_CALL(406544, 0, qct::SupCastLightning);
}

// vr_mg3_supershambler.qc:419
void supsham_magic11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic11, 2);
	// void() supsham_magic11 = [$magic11, supsham_magic12] {};
	QCPP_STATE(75.0f, G->supsham_magic12);
}

// vr_mg3_supershambler.qc:420
void supsham_magic12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic12, 2);
	// void() supsham_magic12 = [$magic12, supsham_run1] {};
	QCPP_STATE(76.0f, G->supsham_run1);
}

// vr_mg3_supershambler.qc:422
void supsham_magic_b1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b1, 2);
	const Ent self = game::self ();
	// void() supsham_magic_b1 = [$magic1, supsham_magic_b2]
	QCPP_STATE(65.0f, G->supsham_magic_b2);
	// ai_face();
	qc::ai_face();
	// sound(self, CHAN_WEAPON, "shambler/sattck1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55596, "shambler/sattck1.wav"), 1.0f, G->TRUE_);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// };
}

// vr_mg3_supershambler.qc:428
void supsham_magic_b2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b2, 2);
	// void() supsham_magic_b2 = [$magic2, supsham_magic_b3] {ai_face();};
	QCPP_STATE(66.0f, G->supsham_magic_b3);
	QCPP_CALL(406562, 0, qct::ai_face);
}

// vr_mg3_supershambler.qc:429
void supsham_magic_b3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b3, 2);
	const Ent self = game::self ();
	// void() supsham_magic_b3 = [$magic3, supsham_magic_b4] {ai_face(); self.nextthink = self.nextthink + 0.2; supsham_makechild(0.7);};
	QCPP_STATE(67.0f, G->supsham_magic_b4);
	qc::ai_face();
	self.set (&qfields::nextthink, self->nextthink + 0.200000003f);
	qc::supsham_makechild(0.699999988f);
}

// vr_mg3_supershambler.qc:430
void supsham_magic_b4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b4, 7);
	const Ent self = game::self ();
	// void() supsham_magic_b4 = [$magic4, supsham_magic_b5] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(1);};
	QCPP_STATE(68.0f, G->supsham_magic_b5);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	qc::supsham_setchildframe(1.0f);
}

// vr_mg3_supershambler.qc:431
void supsham_magic_b5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b5, 7);
	const Ent self = game::self ();
	// void() supsham_magic_b5 = [$magic5, supsham_magic_b6] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(2);};
	QCPP_STATE(69.0f, G->supsham_magic_b6);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	qc::supsham_setchildframe(2.0f);
}

// vr_mg3_supershambler.qc:432
void supsham_magic_b6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b6, 2);
	// void() supsham_magic_b6 = [$magic6, supsham_magic_b9]
	QCPP_STATE(70.0f, G->supsham_magic_b9);
	// supsham_removechild();
	QCPP_CALL(406590, 0, qct::supsham_removechild);
	// SupCastLightning();
	QCPP_CALL(406591, 0, qct::SupCastLightning);
	// sound(self, CHAN_WEAPON, "shambler/sboom.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55597, "shambler/sboom.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(406597, 5, qct::sound);
	// };
}

// vr_mg3_supershambler.qc:438
void supsham_magic_b9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b9, 2);
	// void() supsham_magic_b9 = [$magic9, supsham_magic_b10] {SupCastLightning();};
	QCPP_STATE(73.0f, G->supsham_magic_b10);
	QCPP_CALL(406600, 0, qct::SupCastLightning);
}

// vr_mg3_supershambler.qc:439
void supsham_magic_b10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b10, 2);
	// void() supsham_magic_b10 = [$magic10, supsham_magic_b11] {SupCastLightning();};
	QCPP_STATE(74.0f, G->supsham_magic_b11);
	QCPP_CALL(406603, 0, qct::SupCastLightning);
}

// vr_mg3_supershambler.qc:440
void supsham_magic_b11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b11, 2);
	// void() supsham_magic_b11 = [$magic11, supsham_magic_b12] {};
	QCPP_STATE(75.0f, G->supsham_magic_b12);
}

// vr_mg3_supershambler.qc:441
void supsham_magic_b12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_magic_b12, 2);
	// void() supsham_magic_b12 = [$magic12, supsham_run1] {};
	QCPP_STATE(76.0f, G->supsham_run1);
}

// vr_mg3_supershambler.qc:443
void supsham_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_pain1, 2);
	// void() supsham_pain1 = [$pain1, supsham_pain2] {};
	QCPP_STATE(77.0f, G->supsham_pain2);
}

// vr_mg3_supershambler.qc:444
void supsham_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_pain2, 2);
	// void() supsham_pain2 = [$pain2, supsham_pain3] {};
	QCPP_STATE(78.0f, G->supsham_pain3);
}

// vr_mg3_supershambler.qc:445
void supsham_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_pain3, 2);
	// void() supsham_pain3 = [$pain3, supsham_pain4] {};
	QCPP_STATE(79.0f, G->supsham_pain4);
}

// vr_mg3_supershambler.qc:446
void supsham_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_pain4, 2);
	// void() supsham_pain4 = [$pain4, supsham_pain5] {};
	QCPP_STATE(80.0f, G->supsham_pain5);
}

// vr_mg3_supershambler.qc:447
void supsham_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_pain5, 2);
	// void() supsham_pain5 = [$pain5, supsham_pain6] {};
	QCPP_STATE(81.0f, G->supsham_pain6);
}

// vr_mg3_supershambler.qc:448
void supsham_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_pain6, 2);
	// void() supsham_pain6 = [$pain6, supsham_run1] {};
	QCPP_STATE(82.0f, G->supsham_run1);
}

// vr_mg3_supershambler.qc:451
void supsham_pain (int, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_pain, 6);
	const Ent self = game::self ();
	float t0;
	// sound(self, CHAN_VOICE, "shambler/shurt2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55599, "shambler/shurt2.wav"), 1.0f, G->TRUE_);
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return; // already dying
		return;
	}
	// if(25 + random() * 400 > damage)
	t0 = qbi::random() * 400.0f;
	if ((25.0f + t0) > damage)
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
	// self.pain_finished = time + 5;
	self.set (&qfields::pain_finished, G->time + 5.0f);
	// supsham_removechild();
	qc::supsham_removechild();
	// supsham_pain1();
	qc::supsham_pain1();
	// };
}

// vr_mg3_supershambler.qc:466
void supsham_cleanup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_cleanup, 4);
	int t1 = I(86383); // (read before written on a path: the VM's slot)
	int f, t0;
	// entity f = find(world, classname, "monster_super_shambler");
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53773, "monster_super_shambler"));
	// while(f)
	for (;;)
	{
		frame.loop (1);
		if (!f) break;
		// if(f.owner && f.owner == self && f.health > 0)
		t0 = E(f)->owner.ofs ();
		if (t0)
		{
			t1 = QI(E(f)->owner == G->self);
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			t1 = QI(E(f)->health > 0.0f);
		}
		if (QF(t0) && QF(t1))
		{
			// f.think = f.th_die;
			Ent (f).set (&qfields::think, E(f)->th_die);
			// f.nextthink = time + 0.1;
			t1 = QCPP_ADDRESS(f, fld::nextthink, 406667);
			QCPP_STOREP(t1, QI(G->time + 0.100000001f));
		}
		// f = find(f, classname, "monster_super_shambler");
		f = QBUILTINI(qb::find, f, fld::classname, QSTR(53773, "monster_super_shambler"));
	}
	// }
	// };
}

// vr_mg3_supershambler.qc:479
void supsham_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death1, 2);
	// void() supsham_death1 = [$death1, supsham_death2] {};
	QCPP_STATE(83.0f, G->supsham_death2);
}

// vr_mg3_supershambler.qc:480
void supsham_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death2, 2);
	// void() supsham_death2 = [$death2, supsham_death3] {};
	QCPP_STATE(84.0f, G->supsham_death3);
}

// vr_mg3_supershambler.qc:481
void supsham_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death3, 4);
	const Ent self = game::self ();
	// void() supsham_death3 = [$death3, supsham_death4] {self.solid = SOLID_NOT; supsham_cleanup();};
	QCPP_STATE(85.0f, G->supsham_death4);
	self.set (&qfields::solid, 0.0f);
	qc::supsham_cleanup();
}

// vr_mg3_supershambler.qc:482
void supsham_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death4, 2);
	// void() supsham_death4 = [$death4, supsham_death5] {};
	QCPP_STATE(86.0f, G->supsham_death5);
}

// vr_mg3_supershambler.qc:483
void supsham_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death5, 2);
	// void() supsham_death5 = [$death5, supsham_death6] {};
	QCPP_STATE(87.0f, G->supsham_death6);
}

// vr_mg3_supershambler.qc:484
void supsham_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death6, 2);
	// void() supsham_death6 = [$death6, supsham_death7] {};
	QCPP_STATE(88.0f, G->supsham_death7);
}

// vr_mg3_supershambler.qc:485
void supsham_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death7, 2);
	// void() supsham_death7 = [$death7, supsham_death8] {};
	QCPP_STATE(89.0f, G->supsham_death8);
}

// vr_mg3_supershambler.qc:486
void supsham_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death8, 2);
	// void() supsham_death8 = [$death8, supsham_death9] {};
	QCPP_STATE(90.0f, G->supsham_death9);
}

// vr_mg3_supershambler.qc:487
void supsham_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death9, 2);
	// void() supsham_death9 = [$death9, supsham_death10] {};
	QCPP_STATE(91.0f, G->supsham_death10);
}

// vr_mg3_supershambler.qc:488
void supsham_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death10, 2);
	// void() supsham_death10 = [$death10, supsham_death11] {};
	QCPP_STATE(92.0f, G->supsham_death11);
}

// vr_mg3_supershambler.qc:489
void supsham_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_death11, 2);
	// void() supsham_death11 = [$death11, supsham_death11] {};
	QCPP_STATE(93.0f, G->supsham_death11);
}

// vr_mg3_supershambler.qc:492
void supsham_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_die, 1);
	const Ent self = game::self ();
	// supsham_removechild();
	qc::supsham_removechild();
	// if(self.health < -60)
	if (self->health < -60.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead("progs/h_shams.mdl", self.health);
		qc::ThrowHead(QSTR(53716, "progs/h_shams.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), self->health);
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "shambler/sdeath.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55598, "shambler/sdeath.wav"), 1.0f, G->TRUE_);
	// supsham_death1();
	qc::supsham_death1();
	// };
}

// vr_mg3_supershambler.qc:508
void monster_super_shambler_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_super_shambler_precache, 2);
	// precache_model("owned/mg3/progs/shambler_blood.mdl");
	I(OFS_PARM0) = QSTR(56464, "owned/mg3/progs/shambler_blood.mdl");
	QCPP_BUILTIN(406733, 1, 19); // precache_model
	// precache_model("owned/mg3/progs/rogue/plasma.mdl");
	I(OFS_PARM0) = QSTR(63097, "owned/mg3/progs/rogue/plasma.mdl");
	QCPP_BUILTIN(406735, 1, 19); // precache_model
	// precache_model("progs/s_light.mdl");
	I(OFS_PARM0) = QSTR(55594, "progs/s_light.mdl");
	QCPP_BUILTIN(406737, 1, 19); // precache_model
	// precache_model("progs/h_shams.mdl");
	I(OFS_PARM0) = QSTR(53716, "progs/h_shams.mdl");
	QCPP_BUILTIN(406739, 1, 19); // precache_model
	// precache_model("progs/bolt.mdl");
	I(OFS_PARM0) = QSTR(55595, "progs/bolt.mdl");
	QCPP_BUILTIN(406741, 1, 19); // precache_model
	// precache_sound("shambler/sattck1.wav");
	I(OFS_PARM0) = QSTR(55596, "shambler/sattck1.wav");
	QCPP_BUILTIN(406743, 1, 18); // precache_sound
	// precache_sound("shambler/sboom.wav");
	I(OFS_PARM0) = QSTR(55597, "shambler/sboom.wav");
	QCPP_BUILTIN(406745, 1, 18); // precache_sound
	// precache_sound("shambler/sdeath.wav");
	I(OFS_PARM0) = QSTR(55598, "shambler/sdeath.wav");
	QCPP_BUILTIN(406747, 1, 18); // precache_sound
	// precache_sound("shambler/shurt2.wav");
	I(OFS_PARM0) = QSTR(55599, "shambler/shurt2.wav");
	QCPP_BUILTIN(406749, 1, 18); // precache_sound
	// precache_sound("shambler/sidle.wav");
	I(OFS_PARM0) = QSTR(55600, "shambler/sidle.wav");
	QCPP_BUILTIN(406751, 1, 18); // precache_sound
	// precache_sound("shambler/ssight.wav");
	I(OFS_PARM0) = QSTR(53631, "shambler/ssight.wav");
	QCPP_BUILTIN(406753, 1, 18); // precache_sound
	// precache_sound("shambler/melee1.wav");
	I(OFS_PARM0) = QSTR(55601, "shambler/melee1.wav");
	QCPP_BUILTIN(406755, 1, 18); // precache_sound
	// precache_sound("shambler/melee2.wav");
	I(OFS_PARM0) = QSTR(55602, "shambler/melee2.wav");
	QCPP_BUILTIN(406757, 1, 18); // precache_sound
	// precache_sound("shambler/smack.wav");
	I(OFS_PARM0) = QSTR(55603, "shambler/smack.wav");
	QCPP_BUILTIN(406759, 1, 18); // precache_sound
	// precache_model("progs/zom_gib.mdl");
	I(OFS_PARM0) = QSTR(55616, "progs/zom_gib.mdl");
	QCPP_BUILTIN(406761, 1, 19); // precache_model
	// precache_sound("zombie/z_shot1.wav");
	I(OFS_PARM0) = QSTR(55618, "zombie/z_shot1.wav");
	QCPP_BUILTIN(406763, 1, 18); // precache_sound
	// precache_model("progs/k_spike.mdl");
	I(OFS_PARM0) = QSTR(55560, "progs/k_spike.mdl");
	QCPP_BUILTIN(406765, 1, 19); // precache_model
	// precache_sound("hknight/attack1.wav");
	I(OFS_PARM0) = QSTR(55561, "hknight/attack1.wav");
	QCPP_BUILTIN(406767, 1, 18); // precache_sound
	// };
}

/*QUAKED monster_super_shambler (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine's blood shambler (needs the owned Dawn of the Machine data, else nothing spawns): 2000 health; its smashes and claws spray plasma, it casts lightning near and far (600 to 1000 units), half damage from explosions. 'health_target': its health relays.
*/
// vr_mg3_supershambler.qc:533
void monster_super_shambler ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_super_shambler, 1);
	const Ent self = game::self ();
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_shambler, $death11, $death1, -1, -1); // (the shambler's: its death backwards)
	qc::VR_Knockdown_SetupReverse(G->cvarh_vr_knockdown_chance_shambler, 93.0f, 83.0f, -1.0f, -1.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_SuperShambler_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_SuperShambler_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		return;
	}
	// monster_super_shambler_precache();
	qc::monster_super_shambler_precache();
	// self.classname = "monster_super_shambler";
	self.set (&qfields::classname, game::Str (QSTR(53773, "monster_super_shambler")));
	// self.health = 2000;
	self.set (&qfields::health, 2000.0f);
	// self.frags = 0;
	self.set (&qfields::frags, 0.0f);
	// self.th_stand = supsham_stand1;
	self.set (&qfields::th_stand, G->supsham_stand1);
	// self.th_walk = supsham_walk1;
	self.set (&qfields::th_walk, G->supsham_walk1);
	// self.th_run = supsham_run1;
	self.set (&qfields::th_run, G->supsham_run1);
	// self.th_die = supsham_die;
	self.set (&qfields::th_die, G->supsham_die);
	// self.th_melee = supsham_melee;
	self.set (&qfields::th_melee, G->supsham_melee);
	// self.th_missile = supsham_melee;
	self.set (&qfields::th_missile, G->supsham_melee);
	// self.th_pain = supsham_pain;
	self.set (&qfields::th_pain, G->supsham_pain);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "owned/mg3/progs/shambler_blood.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56464, "owned/mg3/progs/shambler_blood.mdl"));
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_IsShambler ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_IsShambler (I(OFS_PARM0));
}
void MG3_SuperShambler_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_SuperShambler_Available ();
}
void supsham_setchildframe ()
{
	float *const qg = qcvm->globals;
	qc::supsham_setchildframe (F(OFS_PARM0));
	QCPP_DONEG();
}
void supsham_removechild ()
{
	float *const qg = qcvm->globals;
	qc::supsham_removechild ();
	QCPP_DONEG();
}
void supsham_z_offset ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::supsham_z_offset ();
}
void supsham_plasma ()
{
	float *const qg = qcvm->globals;
	qc::supsham_plasma (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void supsham_blast1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_blast1 (QV(OFS_PARM0));
	QCPP_DONEG();
}
void supsham_blast2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_blast2 (QV(OFS_PARM0));
	QCPP_DONEG();
}
void supsham_attack_check ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::supsham_attack_check ();
}
void supsham_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand1 ();
	QCPP_DONEG();
}
void supsham_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand2 ();
	QCPP_DONEG();
}
void supsham_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand3 ();
	QCPP_DONEG();
}
void supsham_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand4 ();
	QCPP_DONEG();
}
void supsham_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand5 ();
	QCPP_DONEG();
}
void supsham_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand6 ();
	QCPP_DONEG();
}
void supsham_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand7 ();
	QCPP_DONEG();
}
void supsham_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand8 ();
	QCPP_DONEG();
}
void supsham_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand9 ();
	QCPP_DONEG();
}
void supsham_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand10 ();
	QCPP_DONEG();
}
void supsham_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand11 ();
	QCPP_DONEG();
}
void supsham_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand12 ();
	QCPP_DONEG();
}
void supsham_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand13 ();
	QCPP_DONEG();
}
void supsham_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand14 ();
	QCPP_DONEG();
}
void supsham_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand15 ();
	QCPP_DONEG();
}
void supsham_stand16 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand16 ();
	QCPP_DONEG();
}
void supsham_stand17 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_stand17 ();
	QCPP_DONEG();
}
void supsham_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk1 ();
	QCPP_DONEG();
}
void supsham_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk2 ();
	QCPP_DONEG();
}
void supsham_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk3 ();
	QCPP_DONEG();
}
void supsham_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk4 ();
	QCPP_DONEG();
}
void supsham_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk5 ();
	QCPP_DONEG();
}
void supsham_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk6 ();
	QCPP_DONEG();
}
void supsham_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk7 ();
	QCPP_DONEG();
}
void supsham_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk8 ();
	QCPP_DONEG();
}
void supsham_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk9 ();
	QCPP_DONEG();
}
void supsham_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk10 ();
	QCPP_DONEG();
}
void supsham_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk11 ();
	QCPP_DONEG();
}
void supsham_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_walk12 ();
	QCPP_DONEG();
}
void supsham_run1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_run1 ();
	QCPP_DONEG();
}
void supsham_run2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_run2 ();
	QCPP_DONEG();
}
void supsham_run3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_run3 ();
	QCPP_DONEG();
}
void supsham_run4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_run4 ();
	QCPP_DONEG();
}
void supsham_run5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_run5 ();
	QCPP_DONEG();
}
void supsham_run6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_run6 ();
	QCPP_DONEG();
}
void supsham_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash1 ();
	QCPP_DONEG();
}
void supsham_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash2 ();
	QCPP_DONEG();
}
void supsham_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash3 ();
	QCPP_DONEG();
}
void supsham_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash4 ();
	QCPP_DONEG();
}
void supsham_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash5 ();
	QCPP_DONEG();
}
void supsham_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash6 ();
	QCPP_DONEG();
}
void supsham_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash7 ();
	QCPP_DONEG();
}
void supsham_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash8 ();
	QCPP_DONEG();
}
void supsham_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash9 ();
	QCPP_DONEG();
}
void supsham_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash10 ();
	QCPP_DONEG();
}
void supsham_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash11 ();
	QCPP_DONEG();
}
void supsham_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_smash12 ();
	QCPP_DONEG();
}
void SupShamClaw ()
{
	float *const qg = qcvm->globals;
	qc::SupShamClaw (F(OFS_PARM0));
	QCPP_DONEG();
}
void supsham_swingl1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingl1 ();
	QCPP_DONEG();
}
void supsham_swingl2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingl2 ();
	QCPP_DONEG();
}
void supsham_swingl3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingl3 ();
	QCPP_DONEG();
}
void supsham_swingl4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingl4 ();
	QCPP_DONEG();
}
void supsham_swingl5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingl5 ();
	QCPP_DONEG();
}
void supsham_swingl6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingl6 ();
	QCPP_DONEG();
}
void supsham_swingl7 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingl7 ();
	QCPP_DONEG();
}
void supsham_swingl8 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingl8 ();
	QCPP_DONEG();
}
void supsham_swingl9 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingl9 ();
	QCPP_DONEG();
}
void supsham_swingr1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingr1 ();
	QCPP_DONEG();
}
void supsham_swingr2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingr2 ();
	QCPP_DONEG();
}
void supsham_swingr3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingr3 ();
	QCPP_DONEG();
}
void supsham_swingr4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingr4 ();
	QCPP_DONEG();
}
void supsham_swingr5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingr5 ();
	QCPP_DONEG();
}
void supsham_swingr6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingr6 ();
	QCPP_DONEG();
}
void supsham_swingr7 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingr7 ();
	QCPP_DONEG();
}
void supsham_swingr8 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingr8 ();
	QCPP_DONEG();
}
void supsham_swingr9 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_swingr9 ();
	QCPP_DONEG();
}
void supsham_melee ()
{
	float *const qg = qcvm->globals;
	qc::supsham_melee ();
	QCPP_DONEG();
}
void SupCastLightning ()
{
	float *const qg = qcvm->globals;
	qc::SupCastLightning ();
	QCPP_DONEG();
}
void supsham_makechild ()
{
	float *const qg = qcvm->globals;
	qc::supsham_makechild (F(OFS_PARM0));
	QCPP_DONEG();
}
void supsham_magic1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic1 ();
	QCPP_DONEG();
}
void supsham_magic2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic2 ();
	QCPP_DONEG();
}
void supsham_magic3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic3 ();
	QCPP_DONEG();
}
void supsham_magic4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic4 ();
	QCPP_DONEG();
}
void supsham_magic5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic5 ();
	QCPP_DONEG();
}
void supsham_magic4b ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic4b ();
	QCPP_DONEG();
}
void supsham_magic5b ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic5b ();
	QCPP_DONEG();
}
void supsham_magic4c ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic4c ();
	QCPP_DONEG();
}
void supsham_magic5c ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic5c ();
	QCPP_DONEG();
}
void supsham_magic6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic6 ();
	QCPP_DONEG();
}
void supsham_magic9 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic9 ();
	QCPP_DONEG();
}
void supsham_magic10 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic10 ();
	QCPP_DONEG();
}
void supsham_magic11 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic11 ();
	QCPP_DONEG();
}
void supsham_magic12 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic12 ();
	QCPP_DONEG();
}
void supsham_magic_b1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b1 ();
	QCPP_DONEG();
}
void supsham_magic_b2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b2 ();
	QCPP_DONEG();
}
void supsham_magic_b3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b3 ();
	QCPP_DONEG();
}
void supsham_magic_b4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b4 ();
	QCPP_DONEG();
}
void supsham_magic_b5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b5 ();
	QCPP_DONEG();
}
void supsham_magic_b6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b6 ();
	QCPP_DONEG();
}
void supsham_magic_b9 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b9 ();
	QCPP_DONEG();
}
void supsham_magic_b10 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b10 ();
	QCPP_DONEG();
}
void supsham_magic_b11 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b11 ();
	QCPP_DONEG();
}
void supsham_magic_b12 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_magic_b12 ();
	QCPP_DONEG();
}
void supsham_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_pain1 ();
	QCPP_DONEG();
}
void supsham_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_pain2 ();
	QCPP_DONEG();
}
void supsham_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_pain3 ();
	QCPP_DONEG();
}
void supsham_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_pain4 ();
	QCPP_DONEG();
}
void supsham_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_pain5 ();
	QCPP_DONEG();
}
void supsham_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_pain6 ();
	QCPP_DONEG();
}
void supsham_pain ()
{
	float *const qg = qcvm->globals;
	qc::supsham_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void supsham_cleanup ()
{
	float *const qg = qcvm->globals;
	qc::supsham_cleanup ();
	QCPP_DONEG();
}
void supsham_death1 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death1 ();
	QCPP_DONEG();
}
void supsham_death2 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death2 ();
	QCPP_DONEG();
}
void supsham_death3 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death3 ();
	QCPP_DONEG();
}
void supsham_death4 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death4 ();
	QCPP_DONEG();
}
void supsham_death5 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death5 ();
	QCPP_DONEG();
}
void supsham_death6 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death6 ();
	QCPP_DONEG();
}
void supsham_death7 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death7 ();
	QCPP_DONEG();
}
void supsham_death8 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death8 ();
	QCPP_DONEG();
}
void supsham_death9 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death9 ();
	QCPP_DONEG();
}
void supsham_death10 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death10 ();
	QCPP_DONEG();
}
void supsham_death11 ()
{
	float *const qg = qcvm->globals;
	qc::supsham_death11 ();
	QCPP_DONEG();
}
void supsham_die ()
{
	float *const qg = qcvm->globals;
	qc::supsham_die ();
	QCPP_DONEG();
}
void monster_super_shambler_precache ()
{
	float *const qg = qcvm->globals;
	qc::monster_super_shambler_precache ();
	QCPP_DONEG();
}
void monster_super_shambler ()
{
	float *const qg = qcvm->globals;
	qc::monster_super_shambler ();
	QCPP_DONEG();
}
} // namespace qct
