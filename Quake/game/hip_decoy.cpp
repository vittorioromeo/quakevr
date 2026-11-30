// hip_decoy.cpp -- the game code of QuakeC's hip_decoy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/vr_util.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int walkframe = 474;
constexpr int frame = 30;
constexpr int weaponframe = 52;
constexpr int classname = 28;
constexpr int view_ofs = 62;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int colormap = 77;
constexpr int origin = 10;
constexpr int target = 90;
constexpr int takedamage = 59;
constexpr int ideal_yaw = 85;
constexpr int yaw_speed = 86;
constexpr int use = 43;
constexpr int flags = 76;
constexpr int targetname = 91;
constexpr int movetarget = 516;
constexpr int goalentity = 88;
constexpr int pausetime = 515;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
constexpr int ChangeYaw = 43;
constexpr int movetogoal = 45;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
constexpr int dprint = 22;
constexpr int vtos = 24;
} // namespace qb
} // namespace

namespace qc
{

// hip_decoy.qc:30
void decoy_stand1 ()
{
	QCPP_ENTERF(6503, 2);
	// void()   decoy_stand1 =[  $axstnd1,   decoy_stand1  ]
	QCPP_STATE(17.0f, G->decoy_stand1);
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// if(self.walkframe >= 5)
	if (E(G->self)->walkframe >= 5.0f)
	{
		// self.walkframe = 0;
		QSETF(G->self, fld::walkframe, 366590, 0.0f);
	}
	// self.frame = $stand1 + self.walkframe;
	QSETF(G->self, fld::frame, 366594, 12.0f + E(G->self)->walkframe);
	// self.walkframe = self.walkframe + 1;
	QSETF(G->self, fld::walkframe, 366598, E(G->self)->walkframe + 1.0f);
	// if(time > self.pausetime)
	if (G->time > E(G->self)->pausetime)
	{
		// self.th_walk();
		QCALLD(E(G->self)->th_walk);
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_decoy.qc:42
void decoy_stand1_pain (int, float)
{
	QCPP_ENTERF(6504, 1);
	// decoy_stand1();
	qc::decoy_stand1();
	// }
	QCPP_LEAVE(); return;
}

// hip_decoy.qc:46
void decoy_walk1 ()
{
	QCPP_ENTERF(6505, 3);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float r;
	int t0;
	// void()   decoy_walk1 =[  $rockrun1,  decoy_walk1  ]
	QCPP_STATE(6.0f, G->decoy_walk1);
	// movetogoal (12);
	QBUILTIN(qb::movetogoal, 12.0f);
	// self.weaponframe=0;
	QSETF(G->self, fld::weaponframe, 366611, 0.0f);
	// if(self.walkframe == 6)
	if (E(G->self)->walkframe == 6.0f)
	{
		// self.walkframe = 0;
		QSETF(G->self, fld::walkframe, 366616, 0.0f);
	}
	// if(self.walkframe == 2 || self.walkframe == 5)
	t0 = QI(E(G->self)->walkframe == 2.0f);
	if (!t0)
	{
		t1 = E(G->self)->walkframe == 5.0f;
	}
	if (QF(t0) || t1)
	{
		// r = random();
		r = qbi::random();
		// if(r < 0.14)
		if (r < 0.140000001f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot1.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56775, "misc/foot1.wav"), 0.5f, G->TRUE_);
			// else if(r < 0.29)
		}
		else if (r < 0.289999992f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot2.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56777, "misc/foot2.wav"), 0.5f, G->TRUE_);
			// else if(r < 0.43)
		}
		else if (r < 0.430000007f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot3.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56779, "misc/foot3.wav"), 0.5f, G->TRUE_);
			// else if(r < 0.58)
		}
		else if (r < 0.579999983f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot4.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56781, "misc/foot4.wav"), 0.5f, G->TRUE_);
			// else if(r < 0.72)
		}
		else if (r < 0.720000029f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot5.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56782, "misc/foot5.wav"), 0.5f, G->TRUE_);
			// else if(r < 0.86)
		}
		else if (r < 0.860000014f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot6.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56783, "misc/foot6.wav"), 0.5f, G->TRUE_);
			// else
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot7.wav", 0.5, ATTN_NORM);
		}
		else
		{
			qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56784, "misc/foot7.wav"), 0.5f, G->TRUE_);
			// self.frame = self.frame + self.walkframe;
		}
	}
	t0 = QI(E(G->self)->frame + E(G->self)->walkframe);
	QSETF(G->self, fld::frame, 366690, QF(t0));
	// self.walkframe = self.walkframe + 1;
	QSETF(G->self, fld::walkframe, 366694, E(G->self)->walkframe + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_decoy.qc:81
void setup_decoy (int decoy)
{
	QCPP_ENTERF(6506, 5);
	int pl;
	// decoy.classname = "monster_decoy";
	QSETI(decoy, fld::classname, 366697, QSTR(53626, "monster_decoy"));
	// setmodel(decoy, "progs/player.mdl");
	QBUILTIN(qb::setmodel, decoy, QSTR(55482, "progs/player.mdl"));
	// setsize(decoy, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, decoy, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// decoy.view_ofs = '0 0 22';
	QSETV3(decoy, fld::view_ofs, 366706, glm::vec3(0.0f, 0.0f, 22.0f));
	// decoy.solid = SOLID_SLIDEBOX;
	QSETF(decoy, fld::solid, 366708, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// decoy.movetype = MOVETYPE_STEP;
	QSETF(decoy, fld::movetype, 366710, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// decoy.health = 3000000;
	QSETF(decoy, fld::health, 366712, 3000000.0f);
	// decoy.th_stand = decoy_stand1;
	QSETI(decoy, fld::th_stand, 366714, G->decoy_stand1);
	// decoy.th_walk = decoy_walk1;
	QSETI(decoy, fld::th_walk, 366716, G->decoy_walk1);
	// decoy.th_run = decoy_walk1;
	QSETI(decoy, fld::th_run, 366718, G->decoy_walk1);
	// decoy.th_missile = decoy_stand1;
	QSETI(decoy, fld::th_missile, 366720, G->decoy_stand1);
	// decoy.th_pain = decoy_stand1_pain;
	QSETI(decoy, fld::th_pain, 366722, G->decoy_stand1_pain);
	// decoy.th_die = decoy_stand1;
	QSETI(decoy, fld::th_die, 366724, G->decoy_stand1);
	// pl = VR_Player();
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// decoy.colormap = pl.colormap;
	QSETF(decoy, fld::colormap, 366732, E(pl)->colormap);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_decoy (1 0 0) (-16 -16 -24) (16 16 40)
*/
// hip_decoy.qc:108
void monster_decoy ()
{
	QCPP_ENTERF(6507, 2);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// setup_decoy(self);
	qc::setup_decoy(G->self);
	// walkmonster_start();
	qc::walkmonster_start();
	// total_monsters = total_monsters - 1;
	G->total_monsters = G->total_monsters - 1.0f;
	// };
	QCPP_LEAVE(); return;
}

// hip_decoy.qc:122
void become_decoy (int targ, glm::vec3 orig)
{
	QCPP_ENTERF(6508, 1);
	int decoy, t0, t1, t2;
	// decoy = hipdecoy = spawn();
	QBUILTIN(qb::spawn);
	G->hipdecoy = I(OFS_RETURN);
	decoy = I(OFS_RETURN);
	// temp = self;
	t0 = G->self;
	// self = decoy;
	G->self = decoy;
	// setup_decoy(decoy);
	qc::setup_decoy(decoy);
	// setorigin(decoy, orig);
	QBUILTIN(qb::setorigin, decoy, orig);
	// decoy.origin = orig;
	QSETV3(decoy, fld::origin, 366755, orig);
	// decoy.target = targ;
	QSETI(decoy, fld::target, 366757, targ);
	// decoy.takedamage = DAMAGE_AIM;
	QSETF(decoy, fld::takedamage, 366759, G->VR_ATT_DAGGER_);
	// decoy.ideal_yaw = decoy.angles * '0 1 0';
	QSETF(decoy, fld::ideal_yaw, 366763, qdot(E(decoy)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// if(!decoy.yaw_speed)
	if (!QI(E(decoy)->yaw_speed))
	{
		// decoy.yaw_speed = 20;
		QSETF(decoy, fld::yaw_speed, 366767, 20.0f);
	}
	// decoy.use = monster_use;
	QSETI(decoy, fld::use, 366769, G->monster_use);
	// decoy.flags = decoy.flags | FL_MONSTER;
	QSETF(decoy, fld::flags, 366773, (float)((int)E(decoy)->flags | (int)G->FL_MONSTER_));
	// if(decoy.target != NULLSTR)
	if (QI(QCPP_SNE(E(decoy)->target, I(616))))
	{
		// decoy.goalentity = decoy.movetarget = find(world, targetname, decoy.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(decoy)->target));
		QSETI(decoy, fld::movetarget, 366782, I(OFS_RETURN));
		QSETI(decoy, fld::goalentity, 366784, I(OFS_RETURN));
		// decoy.ideal_yaw = vectoyaw(decoy.goalentity.origin - decoy.origin);
		QBUILTIN(qb::vectoyaw, E(E(decoy)->goalentity)->origin - E(decoy)->origin);
		QSETF(decoy, fld::ideal_yaw, 366791, F(OFS_RETURN));
		// if(!decoy.movetarget)
		if (!E(decoy)->movetarget)
		{
			// dprint("Monster can't find target at ");
			QBUILTIN(qb::dprint, QSTR(56751, "Monster can't find target at "));
			// dprint(vtos(decoy.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(decoy)->origin));
			// dprint("\n");
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		}
		// if(decoy.movetarget.classname == "path_corner")
		if (QCPP_SEQ(E(E(decoy)->movetarget)->classname, QSTR(55363, "path_corner")))
		{
			// decoy.th_walk();
			QCALLD(E(decoy)->th_walk);
			// else
			// decoy.pausetime = 99999999;
		}
		else
		{
			QSETF(decoy, fld::pausetime, 366810, 100000000.0f);
			// decoy.th_stand();
		}
		QCALLD(E(decoy)->th_stand);
		// else
		// decoy.pausetime = 99999999;
	}
	else
	{
		QSETF(decoy, fld::pausetime, 366815, 100000000.0f);
		// decoy.th_stand();
		QCALLD(E(decoy)->th_stand);
		// decoy.nextthink = decoy.nextthink + random()*0.5;
	}
	t1 = QI(E(decoy)->nextthink);
	t2 = QI(qbi::random() * 0.5f);
	t1 = QI(QF(t1) + QF(t2));
	QSETF(decoy, fld::nextthink, 366823, QF(t1));
	// self = temp;
	G->self = t0;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void decoy_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::decoy_stand1 ();
	QCPP_DONEG();
}
void decoy_stand1_pain ()
{
	float *const qg = qcvm->globals;
	qc::decoy_stand1_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void decoy_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::decoy_walk1 ();
	QCPP_DONEG();
}
void setup_decoy ()
{
	float *const qg = qcvm->globals;
	qc::setup_decoy (I(OFS_PARM0));
	QCPP_DONEG();
}
void monster_decoy ()
{
	float *const qg = qcvm->globals;
	qc::monster_decoy ();
	QCPP_DONEG();
}
void become_decoy ()
{
	float *const qg = qcvm->globals;
	qc::become_decoy (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
