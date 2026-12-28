// vr_mg3_supershambler.cpp -- the game code of QuakeC's vr_mg3_supershambler.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
#include "vr_achieve.h"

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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm lightning_child {63098}; // "lightning_child"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm owned_mg3_progs_rogue_plasma_mdl {63097}; // "owned/mg3/progs/rogue/plasma.mdl"
constexpr game::StrImm owned_mg3_progs_shambler_blood_mdl {56464}; // "owned/mg3/progs/shambler_blood.mdl"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_bolt_mdl {55595}; // "progs/bolt.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_shams_mdl {53716}; // "progs/h_shams.mdl"
constexpr game::StrImm progs_k_spike_mdl {55560}; // "progs/k_spike.mdl"
constexpr game::StrImm progs_s_light_mdl {55594}; // "progs/s_light.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm shambler_melee1_wav {55601}; // "shambler/melee1.wav"
constexpr game::StrImm shambler_melee2_wav {55602}; // "shambler/melee2.wav"
constexpr game::StrImm shambler_sattck1_wav {55596}; // "shambler/sattck1.wav"
constexpr game::StrImm shambler_sboom_wav {55597}; // "shambler/sboom.wav"
constexpr game::StrImm shambler_sdeath_wav {55598}; // "shambler/sdeath.wav"
constexpr game::StrImm shambler_shurt2_wav {55599}; // "shambler/shurt2.wav"
constexpr game::StrImm shambler_sidle_wav {55600}; // "shambler/sidle.wav"
constexpr game::StrImm shambler_smack_wav {55603}; // "shambler/smack.wav"
constexpr game::StrImm shambler_ssight_wav {53631}; // "shambler/ssight.wav"
constexpr game::StrImm zombie_z_shot1_wav {55618}; // "zombie/z_shot1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_supershambler.qc:52
float VR_IsShambler (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_IsShambler);
	int t1 = I (86383); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == "monster_shambler" || e.classname == "monster_super_shambler";
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_shambler));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_super_shambler));
	}
	return QF (t0) || QF (t1);
}

// vr_mg3_supershambler.qc:57
float MG3_SuperShambler_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperShambler_Available);
	float t0;
	// return fileexists("owned/mg3/progs/shambler_blood.mdl") && fileexists("owned/mg3/progs/rogue/plasma.mdl");
	t0 = bi::fileexists (qstr::owned_mg3_progs_shambler_blood_mdl);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_rogue_plasma_mdl);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_supershambler.qc:67
void supsham_setchildframe (Ent self, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_setchildframe);
	int t1 = I (86383); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.supsham_child && self.supsham_child.owner == self && self.supsham_child.classname == "lightning_child")
	t0 = self->supsham_child.ofs ();
	if (t0)
	{
		t1 = QI (E (self->supsham_child)->owner == self);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (self->supsham_child)->classname, qstr::lightning_child));
	}
	if (QF (t0) && QF (t1))
	{
		// self.supsham_child.frame = f;
		self->supsham_child.set (&qfields::frame, f);
	}
	// };
}

// vr_mg3_supershambler.qc:73
void supsham_removechild (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_removechild);
	int t1 = I (86383); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.supsham_child && self.supsham_child.owner == self && self.supsham_child.classname == "lightning_child")
	t0 = self->supsham_child.ofs ();
	if (t0)
	{
		t1 = QI (E (self->supsham_child)->owner == self);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (self->supsham_child)->classname, qstr::lightning_child));
	}
	if (QF (t0) && QF (t1))
	{
		// remove(self.supsham_child);
		bi::remove (self->supsham_child);
	}
	// self.supsham_child = world;
	self.set (&qfields::supsham_child, G->world);
	// };
}

// vr_mg3_supershambler.qc:81
float supsham_z_offset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_z_offset);
	float z, t1;
	glm::vec3 at;
	// vector at = VR_AI_Origin(self.enemy);
	at = qc::VR_AI_Origin (self, self->enemy);
	// float z = at_z - self.origin_z;
	z = at.z - self->origin.z;
	// if(z > 30)
	if (z > 30.0f)
	{
		// return 100 + crandom() * 50;
		t1 = qc::crandom () * 50.0f;
		return 100.0f + t1;
	}
	// if(z < -30)
	if (z < -30.0f)
	{
		// return -100 + crandom() * 50;
		t1 = qc::crandom () * 50.0f;
		return -100.0f + t1;
	}
	// z = vlen(at - self.origin);
	z = qbi::vlen (at - self->origin);
	// if(z > 300)
	if (z > 300.0f)
	{
		// return 50 + crandom() * 25;
		t1 = qc::crandom () * 25.0f;
		return 50.0f + t1;
	}
	// if(z < 150)
	if (z < 150.0f)
	{
		// return -50 + crandom() * 25;
		t1 = qc::crandom () * 25.0f;
		return -50.0f + t1;
	}
	// return 0;
	return 0.0f;
}

// vr_mg3_supershambler.qc:98
void supsham_plasma (glm::vec3 org, glm::vec3 vec, float speed, float up)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_plasma);
	int m, t0;
	// entity m = launch_spike(org, vec);
	m = qc::launch_spike (org, vec).ofs ();
	// m.classname = "knightspike";
	Ent (m).set (&qfields::classname, qstr::knightspike);
	// setmodel(m, "owned/mg3/progs/rogue/plasma.mdl");
	bi::setmodel (Ent (m), qstr::owned_mg3_progs_rogue_plasma_mdl);
	// m.avelocity = '300 300 300';
	Ent (m).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// m.avelocity_x = m.avelocity_x * crandom();
	t0 = QI (E (m)->avelocity.x);
	t0 = QI (QF (t0) * qc::crandom ());
	QSETF (m, fld::avelocity, 405751, QF (t0));
	// m.avelocity_y = m.avelocity_y * crandom();
	t0 = QI (E (m)->avelocity.y);
	t0 = QI (QF (t0) * qc::crandom ());
	QSETF (m, fld::avelocity_y, 405756, QF (t0));
	// m.avelocity_z = m.avelocity_z * crandom();
	t0 = QI (E (m)->avelocity.z);
	t0 = QI (QF (t0) * qc::crandom ());
	QSETF (m, fld::avelocity_z, 405761, QF (t0));
	// m.movetype = MOVETYPE_TOSS;
	Ent (m).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	// setsize(m, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (m), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// m.velocity = vec * speed;
	Ent (m).set (&qfields::velocity, vec * speed);
	// m.velocity_z = up + supsham_z_offset();
	t0 = QI (up + qc::supsham_z_offset (game::self ()));
	QSETF (m, fld::velocity_z, 405774, QF (t0));
	// mg3_supsham_plasma = mg3_supsham_plasma + 1;
	G->mg3_supsham_plasma = G->mg3_supsham_plasma + 1.0f;
	// };
}

// vr_mg3_supershambler.qc:115
void supsham_blast1 (glm::vec3 posOffset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_blast1);
	const Ent self = game::self ();
	float t3 = F (86383); // (read before written on a path: the VM's slot)
	float a;
	int t0;
	glm::vec3 offang, org, vec, v0;
	// if(!self.enemy || !VR_AI_ShotReady(self.origin)) return;
	t0 = QI (QCPP_ENOT (self->enemy));
	if (!t0)
	{
		t3 = !qc::VR_AI_ShotReady (self, self->origin);
	}
	if (QF (t0) || t3)
	{
		return;
	}
	// float a = -5;
	a = -5.0f;
	// while(a <= 5)
	for (;;)
	{
		frame.loop ();
		if (!(a <= 5.0f))
			break;
		// vector offang = vectoangles(VR_AI_Origin(self.enemy) - self.origin);
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		offang = bi::vectoangles (QV (OFS_RETURN) - self->origin);
		// offang_y = offang_y + a * 5;
		offang.y = offang.y + (a * 5.0f);
		// makevectors(offang);
		bi::makevectors (offang);
		// vector org = self.origin + self.mins + self.size * 0.5 + v_forward * 20 + posOffset;
		v0 = self->origin + self->mins;
		v0 = v0 + (self->size * 0.5f);
		org = (v0 + (G->v_forward * 20.0f)) + posOffset;
		// vector vec = normalize(v_forward);
		vec = qbi::normalize (G->v_forward);
		// vec_z = 0 - vec_z + (random() - 0.5) * 0.1;
		t0 = QI (0.0f - vec.z);
		t3 = qbi::random () - 0.5f;
		vec.z = QF (t0) + (t3 * 0.100000001f);
		// supsham_plasma(org, vec, crandom() * 100 + 400, 125 + crandom() * 50);
		t0 = QI (qc::crandom () * 100.0f);
		t0 = QI (QF (t0) + 400.0f);
		t3 = qc::crandom () * 50.0f;
		qc::supsham_plasma (org, vec, QF (t0), 125.0f + t3);
		// a++;
		a = a + 1.0f;
	}
	// }
	// sound(self, CHAN_WEAPON, "zombie/z_shot1.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::zombie_z_shot1_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// vr_mg3_supershambler.qc:134
void supsham_blast2 (glm::vec3 posOffset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_blast2);
	const Ent self = game::self ();
	float t3 = F (86383); // (read before written on a path: the VM's slot)
	float x, y;
	int t0;
	glm::vec3 offang, org, v0;
	// if(!self.enemy || !VR_AI_ShotReady(self.origin)) return;
	t0 = QI (QCPP_ENOT (self->enemy));
	if (!t0)
	{
		t3 = !qc::VR_AI_ShotReady (self, self->origin);
	}
	if (QF (t0) || t3)
	{
		return;
	}
	// float x = -1;
	x = -1.0f;
	// while(x < 2)
	for (;;)
	{
		frame.loop ();
		if (!(x < 2.0f))
			break;
		// float y = -1;
		y = -1.0f;
		// while(y < 2)
		for (;;)
		{
			frame.loop ();
			if (!(y < 2.0f))
				break;
			// vector offang = vectoangles(VR_AI_Origin(self.enemy) - self.origin);
			QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
			offang = bi::vectoangles (QV (OFS_RETURN) - self->origin);
			// offang_y = offang_y + x * (12 + crandom() * 4);
			t0 = QI (qc::crandom () * 4.0f);
			offang.y = offang.y + (x * (12.0f + QF (t0)));
			// offang_x = offang_x + y * (12 + crandom() * 4);
			t0 = QI (qc::crandom () * 4.0f);
			offang.x = offang.x + (y * (12.0f + QF (t0)));
			// makevectors(offang);
			bi::makevectors (offang);
			// vector org = self.origin + self.mins + self.size * 0.5 + v_forward * 20 + posOffset;
			v0 = self->origin + self->mins;
			v0 = v0 + (self->size * 0.5f);
			org = (v0 + (G->v_forward * 20.0f)) + posOffset;
			// supsham_plasma(org, normalize(v_forward), crandom() * 100 + 500, 100 + crandom() * 50);
			v0 = qbi::normalize (G->v_forward);
			t0 = QI (qc::crandom () * 100.0f);
			t0 = QI (QF (t0) + 500.0f);
			t3 = qc::crandom () * 50.0f;
			qc::supsham_plasma (org, v0, QF (t0), 100.0f + t3);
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
float supsham_attack_check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_attack_check);
	float cap, t0;
	// float cap = 3 + floor(random() * 2 + 0.5);
	t0 = qbi::random () * 2.0f;
	cap = 3.0f + qbi::floor (t0 + 0.5f);
	// if(MG3_BloodyNightmare())
	t0 = qc::MG3_BloodyNightmare () != 0.0f;
	if (QI (t0))
	{
		// cap = cap - 1;
		cap = cap - 1.0f;
	}
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// return self.count > cap;
	return self->count > cap;
}

// vr_mg3_supershambler.qc:193
static void supsham_walk12_act (Ent)
{
	QCPP_VM ();
	// void() supsham_walk12 = [$walk12, supsham_walk1]
	bool t0;
	// ai_walk(7);
	qc::ai_walk (7.0f);
	// if(random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shambler/sidle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_sidle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// };
}

// vr_mg3_supershambler.qc:205
static void supsham_run6_act (Ent)
{
	QCPP_VM ();
	// void() supsham_run6 = [$run6, supsham_run1]
	bool t0;
	// ai_run(20);
	qc::ai_run (20.0f);
	// if(random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shambler/sidle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_sidle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// };
}

// vr_mg3_supershambler.qc:212
static void supsham_smash1_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_smash1 = [$smash1, supsham_smash2]
	// sound(self, CHAN_VOICE, "shambler/melee1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_melee1_wav, 1.0f, qk::ATTN_NORM);
	// ai_charge(2);
	qc::ai_charge (self, 2.0f);
	// };
}

// vr_mg3_supershambler.qc:225
static void supsham_smash10_act (Ent)
{
	QCPP_VM ();
	// void() supsham_smash10 = [$smash10, supsham_smash11]
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// supsham_blast1('0 0 0');
	qc::supsham_blast1 (glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// ai_charge(0);
	qc::ai_charge (game::self (), 0.0f);
	// vector delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, TRUE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, 0.0f, 1.0f));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		return;
	}
	// float ldmg = (random() + random() + random()) * 40;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 40.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// sound(self, CHAN_VOICE, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_smack_wav, 1.0f, qk::ATTN_NORM);
	// SpawnMeatSpray(self.origin + v_forward * 16, crandom() * 100 * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI (qc::crandom () * 100.0f);
	qc::SpawnMeatSpray (game::self (), v0, QF (t0) * G->v_right);
	// SpawnMeatSpray(self.origin + v_forward * 16, crandom() * 100 * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI (qc::crandom () * 100.0f);
	qc::SpawnMeatSpray (game::self (), v0, QF (t0) * G->v_right);
	// };
}

// vr_mg3_supershambler.qc:241
static void supsham_smash12_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_smash12 = [$smash12, supsham_run1]
	float t0;
	// ai_charge(4);
	qc::ai_charge (self, 4.0f);
	// if(supsham_attack_check())
	t0 = qc::supsham_attack_check (self) != 0.0f;
	if (QI (t0))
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
	const FnFrame frame (fnum::SupShamClaw);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// ai_charge(10);
	qc::ai_charge (game::self (), 10.0f);
	// vector delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, TRUE, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, 1.0f, 0.0f));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// float ldmg = (random() + random() + random()) * 20;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 20.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// sound(self, CHAN_VOICE, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_smack_wav, 1.0f, qk::ATTN_NORM);
	// if(side)
	if (side != 0.0f)
	{
		// makevectors(self.angles);
		bi::makevectors (E (G->self)->angles);
		// SpawnMeatSpray(self.origin + v_forward * 16, side * v_right);
		v0 = E (G->self)->origin + (G->v_forward * 16.0f);
		qc::SpawnMeatSpray (game::self (), v0, side * G->v_right);
	}
	// };
}

// vr_mg3_supershambler.qc:266
static void supsham_swingl1_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_swingl1 = [$swingl1, supsham_swingl2]
	// sound(self, CHAN_VOICE, "shambler/melee2.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_melee2_wav, 1.0f, qk::ATTN_NORM);
	// ai_charge(5);
	qc::ai_charge (self, 5.0f);
	// };
}

// vr_mg3_supershambler.qc:276
static void supsham_swingl7_act (Ent)
{
	QCPP_VM ();
	// void() supsham_swingl7 = [$swingl7, supsham_swingl8]
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// supsham_blast2(v_right * 16 + '0 0 32');
	qc::supsham_blast2 ((G->v_right * 16.0f) + glm::vec3 (0.0f, 0.0f, 32.0f));
	// ai_charge(5);
	qc::ai_charge (game::self (), 5.0f);
	// SupShamClaw(250);
	qc::SupShamClaw (250.0f);
	// };
}

// vr_mg3_supershambler.qc:284
static void supsham_swingl9_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_swingl9 = [$swingl9, supsham_run1]
	float t0;
	// ai_charge(8);
	qc::ai_charge (self, 8.0f);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// if(supsham_attack_check())
	t0 = qc::supsham_attack_check (self) != 0.0f;
	if (QI (t0))
	{
		// self.think = supsham_magic1;
		self.set (&qfields::think, G->supsham_magic1);
		// };
		return;
	}
	// else if(random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// self.think = supsham_swingr1;
		self.set (&qfields::think, G->supsham_swingr1);
	}
	// };
}

// vr_mg3_supershambler.qc:294
static void supsham_swingr1_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_swingr1 = [$swingr1, supsham_swingr2]
	// sound(self, CHAN_VOICE, "shambler/melee1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_melee1_wav, 1.0f, qk::ATTN_NORM);
	// ai_charge(1);
	qc::ai_charge (self, 1.0f);
	// };
}

// vr_mg3_supershambler.qc:304
static void supsham_swingr7_act (Ent)
{
	QCPP_VM ();
	// void() supsham_swingr7 = [$swingr7, supsham_swingr8]
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// supsham_blast2(v_right * -16 + '0 0 32');
	qc::supsham_blast2 ((G->v_right * -16.0f) + glm::vec3 (0.0f, 0.0f, 32.0f));
	// ai_charge(6);
	qc::ai_charge (game::self (), 6.0f);
	// SupShamClaw(-250);
	qc::SupShamClaw (-250.0f);
	// };
}

// vr_mg3_supershambler.qc:312
static void supsham_swingr9_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_swingr9 = [$swingr9, supsham_run1]
	float t0;
	// ai_charge(1);
	qc::ai_charge (self, 1.0f);
	// ai_charge(10);
	qc::ai_charge (self, 10.0f);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// if(supsham_attack_check())
	t0 = qc::supsham_attack_check (self) != 0.0f;
	if (QI (t0))
	{
		// self.think = supsham_magic1;
		self.set (&qfields::think, G->supsham_magic1);
		// };
		return;
	}
	// else if(random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// self.think = supsham_swingl1;
		self.set (&qfields::think, G->supsham_swingl1);
	}
	// };
}

// vr_mg3_supershambler.qc:328
void supsham_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_melee);
	float t1 = F (86383); // (read before written on a path: the VM's slot)
	float dist, chance, t0;
	glm::vec3 vec, v0;
	// vector vec = self.origin - VR_AI_Origin(self.enemy);
	v0 = self->origin;
	vec = v0 - qc::VR_AI_Origin (self, self->enemy);
	// float dist = vlen(vec);
	dist = qbi::vlen (vec);
	// if(dist < 110)
	if (dist < 110.0f)
	{
		// if(random() < 0.8)
		t0 = qbi::random () < 0.800000012f;
		if (QI (t0))
		{
			// supsham_smash1();
			game::playFrame (G->supsham_smash1, self);
			// else if(random() < 0.5)
			return;
		}
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// supsham_swingl1();
			game::playFrame (G->supsham_swingl1, self);
			// else
			return;
		}
		// supsham_swingr1();
		game::playFrame (G->supsham_swingr1, self);
		// };
		return;
	}
	// else if(dist < 200 || self.wait > time)
	t0 = dist < 200.0f;
	if (!QI (t0))
	{
		t1 = self->wait > G->time;
	}
	if (t0 || t1)
	{
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// float chance = v_right * normalize(vec);
		chance = qdot (G->v_right, qbi::normalize (vec));
		// if(chance < 0.45)
		if (chance < 0.449999988f)
		{
			// supsham_swingr1();
			game::playFrame (G->supsham_swingr1, self);
			// else if(chance < 0.9)
			return;
		}
		if (chance < 0.899999976f)
		{
			// supsham_swingl1();
			game::playFrame (G->supsham_swingl1, self);
			// else
			return;
		}
		// supsham_smash1();
		game::playFrame (G->supsham_smash1, self);
		// };
		return;
	}
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// if(random() > 0.4)
	t0 = qbi::random () > 0.400000006f;
	if (QI (t0))
	{
		// supsham_magic1();
		game::playFrame (G->supsham_magic1, self);
		// self.wait = time + 5;
		self.set (&qfields::wait, G->time + 5.0f);
		// };
		return;
	}
	// supsham_magic_b1();
	game::playFrame (G->supsham_magic_b1, self);
	// self.wait = time + 3;
	self.set (&qfields::wait, G->time + 3.0f);
	// };
}

// vr_mg3_supershambler.qc:369
void SupCastLightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SupCastLightning);
	achieve::bolt (game::self ());
	float dist;
	glm::vec3 org, dir, v0;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	// ai_face();
	qc::ai_face (game::self ());
	// vector org = self.origin + '0 0 40';
	org = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 40.0f);
	// vector dir = VR_AI_Origin(self.enemy) + '0 0 16' - org;
	v0 = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) + glm::vec3 (0.0f, 0.0f, 16.0f);
	dir = v0 - org;
	// float dist = max(600, min(vlen(dir), 1000));
	dist = qbi::max_ (600.0f, qbi::min_ (qbi::vlen (dir), 1000.0f));
	// self.frags = self.frags + 1; // (upstream: its casts counted on .frags)
	game::self ().set (&qfields::frags, E (G->self)->frags + 1.0f);
	// mg3_supsham_bolts = mg3_supsham_bolts + 1;
	G->mg3_supsham_bolts = G->mg3_supsham_bolts + 1.0f;
	// VR_AI_Lightning(org, normalize(dir), dist, TE_LIGHTNING1, 10);
	qc::VR_AI_Lightning (org, qbi::normalize (dir), dist, TE_LIGHTNING1, 10.0f);
	// };
}

// vr_mg3_supershambler.qc:382
void supsham_makechild (Ent self, float xLife)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_makechild);
	int o;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// ai_face();
	qc::ai_face (self);
	// supsham_removechild();
	qc::supsham_removechild (self);
	// entity o = spawn();
	o = bi::spawn ().ofs ();
	// self.supsham_child = o;
	self.set (&qfields::supsham_child, Ent (o));
	// o.owner = self;
	Ent (o).set (&qfields::owner, self);
	// o.classname = "lightning_child";
	Ent (o).set (&qfields::classname, qstr::lightning_child);
	// setmodel(o, "progs/s_light.mdl");
	bi::setmodel (Ent (o), qstr::progs_s_light_mdl);
	// setorigin(o, self.origin);
	bi::setorigin (Ent (o), self->origin);
	// o.angles = self.angles;
	Ent (o).set (&qfields::angles, self->angles);
	// o.nextthink = time + xLife;
	Ent (o).set (&qfields::nextthink, G->time + xLife);
	// o.think = SUB_Remove;
	Ent (o).set (&qfields::think, G->SUB_Remove);
	// };
}

// vr_mg3_supershambler.qc:397
static void supsham_magic1_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic1 = [$magic1, supsham_magic2]
	// ai_face();
	qc::ai_face (self);
	// sound(self, CHAN_WEAPON, "shambler/sattck1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::shambler_sattck1_wav, 1.0f, qk::ATTN_NORM);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// };
}

// vr_mg3_supershambler.qc:404
static void supsham_magic3_act (Ent self)
{
	// void() supsham_magic3 = [$magic3, supsham_magic4] {ai_face(); self.nextthink = self.nextthink + 0.2; supsham_makechild(1.4);};
	qc::ai_face (self);
	self.set (&qfields::nextthink, self->nextthink + 0.200000003f);
	qc::supsham_makechild (self, 1.39999998f);
}

// vr_mg3_supershambler.qc:405
static void supsham_magic4_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic4 = [$magic4, supsham_magic5] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(1);};
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::supsham_setchildframe (self, 1.0f);
}

// vr_mg3_supershambler.qc:406
static void supsham_magic5_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic5 = [$magic5, supsham_magic4b] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(2);};
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::supsham_setchildframe (self, 2.0f);
}

// vr_mg3_supershambler.qc:407
static void supsham_magic4b_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic4b = [$magic4, supsham_magic5b] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(3);};
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::supsham_setchildframe (self, 3.0f);
}

// vr_mg3_supershambler.qc:408
static void supsham_magic5b_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic5b = [$magic5, supsham_magic4c] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(2);};
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::supsham_setchildframe (self, 2.0f);
}

// vr_mg3_supershambler.qc:409
static void supsham_magic4c_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic4c = [$magic4, supsham_magic5c] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(1);};
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::supsham_setchildframe (self, 1.0f);
}

// vr_mg3_supershambler.qc:410
static void supsham_magic5c_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic5c = [$magic5, supsham_magic6] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(2);};
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::supsham_setchildframe (self, 2.0f);
}

// vr_mg3_supershambler.qc:411
static void supsham_magic6_act (Ent)
{
	QCPP_VM ();
	// void() supsham_magic6 = [$magic6, supsham_magic9]
	// supsham_removechild();
	qc::supsham_removechild (game::self ());
	// SupCastLightning();
	qc::SupCastLightning ();
	// sound(self, CHAN_WEAPON, "shambler/sboom.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::shambler_sboom_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// vr_mg3_supershambler.qc:422
static void supsham_magic_b1_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic_b1 = [$magic1, supsham_magic_b2]
	// ai_face();
	qc::ai_face (self);
	// sound(self, CHAN_WEAPON, "shambler/sattck1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::shambler_sattck1_wav, 1.0f, qk::ATTN_NORM);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// };
}

// vr_mg3_supershambler.qc:429
static void supsham_magic_b3_act (Ent self)
{
	// void() supsham_magic_b3 = [$magic3, supsham_magic_b4] {ai_face(); self.nextthink = self.nextthink + 0.2; supsham_makechild(0.7);};
	qc::ai_face (self);
	self.set (&qfields::nextthink, self->nextthink + 0.200000003f);
	qc::supsham_makechild (self, 0.699999988f);
}

// vr_mg3_supershambler.qc:430
static void supsham_magic_b4_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic_b4 = [$magic4, supsham_magic_b5] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(1);};
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::supsham_setchildframe (self, 1.0f);
}

// vr_mg3_supershambler.qc:431
static void supsham_magic_b5_act (Ent self)
{
	QCPP_VM ();
	// void() supsham_magic_b5 = [$magic5, supsham_magic_b6] {self.effects = self.effects | EF_MUZZLEFLASH; supsham_setchildframe(2);};
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::supsham_setchildframe (self, 2.0f);
}

// vr_mg3_supershambler.qc:432
static void supsham_magic_b6_act (Ent)
{
	QCPP_VM ();
	// void() supsham_magic_b6 = [$magic6, supsham_magic_b9]
	// supsham_removechild();
	qc::supsham_removechild (game::self ());
	// SupCastLightning();
	qc::SupCastLightning ();
	// sound(self, CHAN_WEAPON, "shambler/sboom.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::shambler_sboom_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// vr_mg3_supershambler.qc:451
void supsham_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_pain);
	float t0;
	// sound(self, CHAN_VOICE, "shambler/shurt2.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_shurt2_wav, 1.0f, qk::ATTN_NORM);
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return; // already dying
		return;
	}
	// if(25 + random() * 400 > damage)
	t0 = qbi::random () * 400.0f;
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
	qc::supsham_removechild (self);
	// supsham_pain1();
	game::playFrame (G->supsham_pain1);
	// };
}

// vr_mg3_supershambler.qc:466
void supsham_cleanup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_cleanup);
	int t1 = I (86383); // (read before written on a path: the VM's slot)
	int f, t0;
	// entity f = find(world, classname, "monster_super_shambler");
	f = bi::find (G->world, fld::classname, qstr::monster_super_shambler).ofs ();
	// while(f)
	for (;;)
	{
		frame.loop ();
		if (!f)
			break;
		// if(f.owner && f.owner == self && f.health > 0)
		t0 = E (f)->owner.ofs ();
		if (t0)
		{
			t1 = QI (E (f)->owner == self);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (E (f)->health > 0.0f);
		}
		if (QF (t0) && QF (t1))
		{
			// f.think = f.th_die;
			Ent (f).set (&qfields::think, E (f)->th_die);
			// f.nextthink = time + 0.1;
			t1 = QCPP_ADDRESS (f, fld::nextthink, 406667);
			QCPP_STOREP (t1, QI (G->time + 0.100000001f));
		}
		// f = find(f, classname, "monster_super_shambler");
		f = bi::find (Ent (f), fld::classname, qstr::monster_super_shambler).ofs ();
	}
	// }
	// };
}

// vr_mg3_supershambler.qc:492
void supsham_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::supsham_die);
	// supsham_removechild();
	qc::supsham_removechild (self);
	// if(self.health < -60)
	if (self->health < -60.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		// ThrowHead("progs/h_shams.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_shams_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "shambler/sdeath.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_sdeath_wav, 1.0f, qk::ATTN_NORM);
	// supsham_death1();
	game::playFrame (G->supsham_death1);
	// };
}

// vr_mg3_supershambler.qc:508
void monster_super_shambler_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_super_shambler_precache);
	// precache_model("owned/mg3/progs/shambler_blood.mdl");
	bi::precache_model (qstr::owned_mg3_progs_shambler_blood_mdl);
	// precache_model("owned/mg3/progs/rogue/plasma.mdl");
	bi::precache_model (qstr::owned_mg3_progs_rogue_plasma_mdl);
	// precache_model("progs/s_light.mdl");
	bi::precache_model (qstr::progs_s_light_mdl);
	// precache_model("progs/h_shams.mdl");
	bi::precache_model (qstr::progs_h_shams_mdl);
	// precache_model("progs/bolt.mdl");
	bi::precache_model (qstr::progs_bolt_mdl);
	// precache_sound("shambler/sattck1.wav");
	bi::precache_sound (qstr::shambler_sattck1_wav);
	// precache_sound("shambler/sboom.wav");
	bi::precache_sound (qstr::shambler_sboom_wav);
	// precache_sound("shambler/sdeath.wav");
	bi::precache_sound (qstr::shambler_sdeath_wav);
	// precache_sound("shambler/shurt2.wav");
	bi::precache_sound (qstr::shambler_shurt2_wav);
	// precache_sound("shambler/sidle.wav");
	bi::precache_sound (qstr::shambler_sidle_wav);
	// precache_sound("shambler/ssight.wav");
	bi::precache_sound (qstr::shambler_ssight_wav);
	// precache_sound("shambler/melee1.wav");
	bi::precache_sound (qstr::shambler_melee1_wav);
	// precache_sound("shambler/melee2.wav");
	bi::precache_sound (qstr::shambler_melee2_wav);
	// precache_sound("shambler/smack.wav");
	bi::precache_sound (qstr::shambler_smack_wav);
	// precache_model("progs/zom_gib.mdl");
	bi::precache_model (qstr::progs_zom_gib_mdl);
	// precache_sound("zombie/z_shot1.wav");
	bi::precache_sound (qstr::zombie_z_shot1_wav);
	// precache_model("progs/k_spike.mdl");
	bi::precache_model (qstr::progs_k_spike_mdl);
	// precache_sound("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// };
}

/*QUAKED monster_super_shambler (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine's blood shambler (needs the owned Dawn of the Machine data, else nothing spawns): 2000 health; its smashes and claws spray plasma, it casts lightning near and far (600 to 1000 units), half damage from explosions. 'health_target': its health relays.
*/
// vr_mg3_supershambler.qc:533
void monster_super_shambler (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_super_shambler);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_shambler, $death11, $death1, -1, -1); // (the shambler's: its death backwards)
	qc::VR_Knockdown_SetupReverse (self, G->cvarh_vr_knockdown_chance_shambler, 93.0f, 83.0f, -1.0f, -1.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_SuperShambler_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn (self, qc::MG3_SuperShambler_Available (), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		return;
	}
	// monster_super_shambler_precache();
	qc::monster_super_shambler_precache ();
	// self.classname = "monster_super_shambler";
	self.set (&qfields::classname, qstr::monster_super_shambler);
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
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, "owned/mg3/progs/shambler_blood.mdl");
	bi::setmodel (self, qstr::owned_mg3_progs_shambler_blood_mdl);
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	bi::setsize (self, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_vr_mg3_supershambler[] = {
	// vr_mg3_supershambler.qc:164
	{fnum::supsham_stand1, 0, fnum::supsham_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::supsham_stand2, 1, fnum::supsham_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::supsham_stand3, 2, fnum::supsham_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::supsham_stand4, 3, fnum::supsham_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::supsham_stand5, 4, fnum::supsham_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::supsham_stand6, 5, fnum::supsham_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::supsham_stand7, 6, fnum::supsham_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::supsham_stand8, 7, fnum::supsham_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::supsham_stand9, 8, fnum::supsham_stand10, [] (Ent) { qc::ai_stand (); }}, // $stand9
	{fnum::supsham_stand10, 9, fnum::supsham_stand11, [] (Ent) { qc::ai_stand (); }}, // $stand10
	{fnum::supsham_stand11, 10, fnum::supsham_stand12, [] (Ent) { qc::ai_stand (); }}, // $stand11
	{fnum::supsham_stand12, 11, fnum::supsham_stand13, [] (Ent) { qc::ai_stand (); }}, // $stand12
	{fnum::supsham_stand13, 12, fnum::supsham_stand14, [] (Ent) { qc::ai_stand (); }}, // $stand13
	{fnum::supsham_stand14, 13, fnum::supsham_stand15, [] (Ent) { qc::ai_stand (); }}, // $stand14
	{fnum::supsham_stand15, 14, fnum::supsham_stand16, [] (Ent) { qc::ai_stand (); }}, // $stand15
	{fnum::supsham_stand16, 15, fnum::supsham_stand17, [] (Ent) { qc::ai_stand (); }}, // $stand16
	{fnum::supsham_stand17, 16, fnum::supsham_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand17

	// vr_mg3_supershambler.qc:182
	{fnum::supsham_walk1, 17, fnum::supsham_walk2, [] (Ent) { qc::ai_walk (10.0f); }}, // $walk1
	{fnum::supsham_walk2, 18, fnum::supsham_walk3, [] (Ent) { qc::ai_walk (9.0f); }}, // $walk2
	{fnum::supsham_walk3, 19, fnum::supsham_walk4, [] (Ent) { qc::ai_walk (9.0f); }}, // $walk3
	{fnum::supsham_walk4, 20, fnum::supsham_walk5, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk4
	{fnum::supsham_walk5, 21, fnum::supsham_walk6, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk5
	{fnum::supsham_walk6, 22, fnum::supsham_walk7, [] (Ent) { qc::ai_walk (12.0f); }}, // $walk6
	{fnum::supsham_walk7, 23, fnum::supsham_walk8, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk7
	{fnum::supsham_walk8, 24, fnum::supsham_walk9, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk8
	{fnum::supsham_walk9, 25, fnum::supsham_walk10, [] (Ent) { qc::ai_walk (13.0f); }}, // $walk9
	{fnum::supsham_walk10, 26, fnum::supsham_walk11, [] (Ent) { qc::ai_walk (9.0f); }}, // $walk10
	{fnum::supsham_walk11, 27, fnum::supsham_walk12, [] (Ent) { qc::ai_walk (7.0f); }}, // $walk11
	{fnum::supsham_walk12, 28, fnum::supsham_walk1, supsham_walk12_act}, // $walk12

	// vr_mg3_supershambler.qc:200
	{fnum::supsham_run1, 29, fnum::supsham_run2, [] (Ent self) { qc::supsham_removechild (self); qc::ai_run (20.0f); }}, // $run1
	{fnum::supsham_run2, 30, fnum::supsham_run3, [] (Ent) { qc::ai_run (24.0f); }}, // $run2
	{fnum::supsham_run3, 31, fnum::supsham_run4, [] (Ent) { qc::ai_run (20.0f); }}, // $run3
	{fnum::supsham_run4, 32, fnum::supsham_run5, [] (Ent) { qc::ai_run (20.0f); }}, // $run4
	{fnum::supsham_run5, 33, fnum::supsham_run6, [] (Ent) { qc::ai_run (24.0f); }}, // $run5
	{fnum::supsham_run6, 34, fnum::supsham_run1, supsham_run6_act}, // $run6

	// vr_mg3_supershambler.qc:212
	{fnum::supsham_smash1, 35, fnum::supsham_smash2, supsham_smash1_act}, // $smash1
	{fnum::supsham_smash2, 36, fnum::supsham_smash3, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $smash2
	{fnum::supsham_smash3, 37, fnum::supsham_smash4, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $smash3
	{fnum::supsham_smash4, 38, fnum::supsham_smash5, [] (Ent self) { qc::ai_charge (self, 5.0f); }}, // $smash4
	{fnum::supsham_smash5, 39, fnum::supsham_smash6, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $smash5
	{fnum::supsham_smash6, 40, fnum::supsham_smash7, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $smash6
	{fnum::supsham_smash7, 41, fnum::supsham_smash8, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash7
	{fnum::supsham_smash8, 42, fnum::supsham_smash9, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash8
	{fnum::supsham_smash9, 43, fnum::supsham_smash10, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash9
	{fnum::supsham_smash10, 44, fnum::supsham_smash11, supsham_smash10_act}, // $smash10
	{fnum::supsham_smash11, 45, fnum::supsham_smash12, [] (Ent self) { qc::ai_charge (self, 5.0f); }}, // $smash11
	{fnum::supsham_smash12, 46, fnum::supsham_run1, supsham_smash12_act}, // $smash12

	// vr_mg3_supershambler.qc:266
	{fnum::supsham_swingl1, 56, fnum::supsham_swingl2, supsham_swingl1_act}, // $swingl1
	{fnum::supsham_swingl2, 57, fnum::supsham_swingl3, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $swingl2
	{fnum::supsham_swingl3, 58, fnum::supsham_swingl4, [] (Ent self) { qc::ai_charge (self, 7.0f); }}, // $swingl3
	{fnum::supsham_swingl4, 59, fnum::supsham_swingl5, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $swingl4
	{fnum::supsham_swingl5, 60, fnum::supsham_swingl6, [] (Ent self) { qc::ai_charge (self, 7.0f); }}, // $swingl5
	{fnum::supsham_swingl6, 61, fnum::supsham_swingl7, [] (Ent self) { qc::ai_charge (self, 9.0f); }}, // $swingl6
	{fnum::supsham_swingl7, 62, fnum::supsham_swingl8, supsham_swingl7_act}, // $swingl7
	{fnum::supsham_swingl8, 63, fnum::supsham_swingl9, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $swingl8
	{fnum::supsham_swingl9, 64, fnum::supsham_run1, supsham_swingl9_act}, // $swingl9

	// vr_mg3_supershambler.qc:294
	{fnum::supsham_swingr1, 47, fnum::supsham_swingr2, supsham_swingr1_act}, // $swingr1
	{fnum::supsham_swingr2, 48, fnum::supsham_swingr3, [] (Ent self) { qc::ai_charge (self, 8.0f); }}, // $swingr2
	{fnum::supsham_swingr3, 49, fnum::supsham_swingr4, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $swingr3
	{fnum::supsham_swingr4, 50, fnum::supsham_swingr5, [] (Ent self) { qc::ai_charge (self, 7.0f); }}, // $swingr4
	{fnum::supsham_swingr5, 51, fnum::supsham_swingr6, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $swingr5
	{fnum::supsham_swingr6, 52, fnum::supsham_swingr7, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $swingr6
	{fnum::supsham_swingr7, 53, fnum::supsham_swingr8, supsham_swingr7_act}, // $swingr7
	{fnum::supsham_swingr8, 54, fnum::supsham_swingr9, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $swingr8
	{fnum::supsham_swingr9, 55, fnum::supsham_run1, supsham_swingr9_act}, // $swingr9

	// vr_mg3_supershambler.qc:397
	{fnum::supsham_magic1, 65, fnum::supsham_magic2, supsham_magic1_act}, // $magic1
	{fnum::supsham_magic2, 66, fnum::supsham_magic3, [] (Ent self) { qc::ai_face (self); }}, // $magic2
	{fnum::supsham_magic3, 67, fnum::supsham_magic4, supsham_magic3_act}, // $magic3
	{fnum::supsham_magic4, 68, fnum::supsham_magic5, supsham_magic4_act}, // $magic4
	{fnum::supsham_magic5, 69, fnum::supsham_magic4b, supsham_magic5_act}, // $magic5

	// vr_mg3_supershambler.qc:407
	{fnum::supsham_magic4b, 68, fnum::supsham_magic5b, supsham_magic4b_act}, // $magic4

	// vr_mg3_supershambler.qc:408
	{fnum::supsham_magic5b, 69, fnum::supsham_magic4c, supsham_magic5b_act}, // $magic5

	// vr_mg3_supershambler.qc:409
	{fnum::supsham_magic4c, 68, fnum::supsham_magic5c, supsham_magic4c_act}, // $magic4

	// vr_mg3_supershambler.qc:410
	{fnum::supsham_magic5c, 69, fnum::supsham_magic6, supsham_magic5c_act}, // $magic5

	// vr_mg3_supershambler.qc:411
	{fnum::supsham_magic6, 70, fnum::supsham_magic9, supsham_magic6_act}, // $magic6
	{fnum::supsham_magic9, 73, fnum::supsham_magic10, [] (Ent) { qc::SupCastLightning (); }}, // $magic9
	{fnum::supsham_magic10, 74, fnum::supsham_magic11, [] (Ent) { qc::SupCastLightning (); }}, // $magic10
	{fnum::supsham_magic11, 75, fnum::supsham_magic12}, // $magic11
	{fnum::supsham_magic12, 76, fnum::supsham_run1}, // $magic12

	// vr_mg3_supershambler.qc:422
	{fnum::supsham_magic_b1, 65, fnum::supsham_magic_b2, supsham_magic_b1_act}, // $magic1
	{fnum::supsham_magic_b2, 66, fnum::supsham_magic_b3, [] (Ent self) { qc::ai_face (self); }}, // $magic2
	{fnum::supsham_magic_b3, 67, fnum::supsham_magic_b4, supsham_magic_b3_act}, // $magic3
	{fnum::supsham_magic_b4, 68, fnum::supsham_magic_b5, supsham_magic_b4_act}, // $magic4
	{fnum::supsham_magic_b5, 69, fnum::supsham_magic_b6, supsham_magic_b5_act}, // $magic5
	{fnum::supsham_magic_b6, 70, fnum::supsham_magic_b9, supsham_magic_b6_act}, // $magic6
	{fnum::supsham_magic_b9, 73, fnum::supsham_magic_b10, [] (Ent) { qc::SupCastLightning (); }}, // $magic9
	{fnum::supsham_magic_b10, 74, fnum::supsham_magic_b11, [] (Ent) { qc::SupCastLightning (); }}, // $magic10
	{fnum::supsham_magic_b11, 75, fnum::supsham_magic_b12}, // $magic11
	{fnum::supsham_magic_b12, 76, fnum::supsham_run1}, // $magic12

	// vr_mg3_supershambler.qc:443
	{fnum::supsham_pain1, 77, fnum::supsham_pain2}, // $pain1
	{fnum::supsham_pain2, 78, fnum::supsham_pain3}, // $pain2
	{fnum::supsham_pain3, 79, fnum::supsham_pain4}, // $pain3
	{fnum::supsham_pain4, 80, fnum::supsham_pain5}, // $pain4
	{fnum::supsham_pain5, 81, fnum::supsham_pain6}, // $pain5
	{fnum::supsham_pain6, 82, fnum::supsham_run1}, // $pain6

	// vr_mg3_supershambler.qc:479
	{fnum::supsham_death1, 83, fnum::supsham_death2}, // $death1
	{fnum::supsham_death2, 84, fnum::supsham_death3}, // $death2
	{fnum::supsham_death3, 85, fnum::supsham_death4, [] (Ent self) { self.set (&qfields::solid, 0.0f); qc::supsham_cleanup (self); }}, // $death3
	{fnum::supsham_death4, 86, fnum::supsham_death5}, // $death4
	{fnum::supsham_death5, 87, fnum::supsham_death6}, // $death5
	{fnum::supsham_death6, 88, fnum::supsham_death7}, // $death6
	{fnum::supsham_death7, 89, fnum::supsham_death8}, // $death7
	{fnum::supsham_death8, 90, fnum::supsham_death9}, // $death8
	{fnum::supsham_death9, 91, fnum::supsham_death10}, // $death9
	{fnum::supsham_death10, 92, fnum::supsham_death11}, // $death10
	{fnum::supsham_death11, 93, fnum::supsham_death11}, // $death11
};
// clang-format on
extern const game::FrameTable vr_mg3_supershambler_frames {frames_vr_mg3_supershambler,
                                                           (int)Q_COUNTOF (frames_vr_mg3_supershambler)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_IsShambler ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_IsShambler (Ent (I (OFS_PARM0)));
}
void MG3_SuperShambler_Available ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_SuperShambler_Available ();
}
void supsham_setchildframe ()
{
	float* const qg = qcvm->globals;
	qc::supsham_setchildframe (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void supsham_removechild ()
{
	float* const qg = qcvm->globals;
	qc::supsham_removechild (game::self ());
	QCPP_DONEG ();
}
void supsham_z_offset ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::supsham_z_offset (game::self ());
}
void supsham_plasma ()
{
	float* const qg = qcvm->globals;
	qc::supsham_plasma (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void supsham_blast1 ()
{
	float* const qg = qcvm->globals;
	qc::supsham_blast1 (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void supsham_blast2 ()
{
	float* const qg = qcvm->globals;
	qc::supsham_blast2 (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void supsham_attack_check ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::supsham_attack_check (game::self ());
}
void SupShamClaw ()
{
	float* const qg = qcvm->globals;
	qc::SupShamClaw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void supsham_melee ()
{
	float* const qg = qcvm->globals;
	qc::supsham_melee (game::self ());
	QCPP_DONEG ();
}
void SupCastLightning ()
{
	float* const qg = qcvm->globals;
	qc::SupCastLightning ();
	QCPP_DONEG ();
}
void supsham_makechild ()
{
	float* const qg = qcvm->globals;
	qc::supsham_makechild (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void supsham_pain ()
{
	float* const qg = qcvm->globals;
	qc::supsham_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void supsham_cleanup ()
{
	float* const qg = qcvm->globals;
	qc::supsham_cleanup (game::self ());
	QCPP_DONEG ();
}
void supsham_die ()
{
	float* const qg = qcvm->globals;
	qc::supsham_die (game::self ());
	QCPP_DONEG ();
}
void monster_super_shambler_precache ()
{
	float* const qg = qcvm->globals;
	qc::monster_super_shambler_precache ();
	QCPP_DONEG ();
}
void monster_super_shambler ()
{
	float* const qg = qcvm->globals;
	qc::monster_super_shambler (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
