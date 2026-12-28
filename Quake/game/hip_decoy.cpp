// hip_decoy.cpp -- the game code of QuakeC's hip_decoy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/vr_util.h"
#include "gview/hip_decoy.h"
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
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int decoy_stand1 = 6503;
constexpr int decoy_stand1_pain = 6504;
constexpr int decoy_walk1 = 6505;
constexpr int setup_decoy = 6506;
constexpr int monster_decoy = 6507;
constexpr int become_decoy = 6508;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm misc_foot1_wav {56775}; // "misc/foot1.wav"
constexpr game::StrImm misc_foot2_wav {56777}; // "misc/foot2.wav"
constexpr game::StrImm misc_foot3_wav {56779}; // "misc/foot3.wav"
constexpr game::StrImm misc_foot4_wav {56781}; // "misc/foot4.wav"
constexpr game::StrImm misc_foot5_wav {56782}; // "misc/foot5.wav"
constexpr game::StrImm misc_foot6_wav {56783}; // "misc/foot6.wav"
constexpr game::StrImm misc_foot7_wav {56784}; // "misc/foot7.wav"
constexpr game::StrImm monster_can_t_find_target_at {56751}; // "Monster can't find target at "
constexpr game::StrImm monster_decoy {53626}; // "monster_decoy"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_decoy.qc:30
static void decoy_stand1_act (Ent)
{
	QCPP_VM ();
	// void()   decoy_stand1 =[  $axstnd1,   decoy_stand1  ]
	// ChangeYaw();
	bi::ChangeYaw ();
	// if(self.walkframe >= 5)
	if (E (G->self)->walkframe >= 5.0f)
	{
		// self.walkframe = 0;
		game::self ().set (&qfields::walkframe, 0.0f);
	}
	// self.frame = $stand1 + self.walkframe;
	game::self ().set (&qfields::frame, 12.0f + E (G->self)->walkframe);
	// self.walkframe = self.walkframe + 1;
	game::self ().set (&qfields::walkframe, E (G->self)->walkframe + 1.0f);
	// if(time > self.pausetime)
	if (G->time > E (G->self)->pausetime)
	{
		// self.th_walk();
		QCALLD (E (G->self)->th_walk);
	}
	// };
}

// hip_decoy.qc:42
void decoy_stand1_pain (Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::decoy_stand1_pain);
	// decoy_stand1();
	game::playFrame (G->decoy_stand1);
	// }
}

// hip_decoy.qc:46
static void decoy_walk1_act (Ent self)
{
	QCPP_VM ();
	// void()   decoy_walk1 =[  $rockrun1,  decoy_walk1  ]
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float r;
	int t0;
	// movetogoal (12);
	bi::movetogoal (12.0f);
	// self.weaponframe=0;
	self.set (&qfields::weaponframe, 0.0f);
	// if(self.walkframe == 6)
	if (self->walkframe == 6.0f)
	{
		// self.walkframe = 0;
		self.set (&qfields::walkframe, 0.0f);
	}
	// if(self.walkframe == 2 || self.walkframe == 5)
	t0 = QI (self->walkframe == 2.0f);
	if (!t0)
	{
		t1 = self->walkframe == 5.0f;
	}
	if (QF (t0) || t1)
	{
		// r = random();
		r = qbi::random ();
		// if(r < 0.14)
		if (r < 0.140000001f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot1.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot1_wav, 0.5f, qk::ATTN_NORM);
			// else if(r < 0.29)
		}
		else if (r < 0.289999992f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot2.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot2_wav, 0.5f, qk::ATTN_NORM);
			// else if(r < 0.43)
		}
		else if (r < 0.430000007f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot3.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot3_wav, 0.5f, qk::ATTN_NORM);
			// else if(r < 0.58)
		}
		else if (r < 0.579999983f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot4.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot4_wav, 0.5f, qk::ATTN_NORM);
			// else if(r < 0.72)
		}
		else if (r < 0.720000029f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot5.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot5_wav, 0.5f, qk::ATTN_NORM);
			// else if(r < 0.86)
		}
		else if (r < 0.860000014f)
		{
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot6.wav", 0.5, ATTN_NORM);
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot6_wav, 0.5f, qk::ATTN_NORM);
			// else
			// VR_SoundVaried(self, CHAN_AUTO, "misc/foot7.wav", 0.5, ATTN_NORM);
		}
		else
		{
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot7_wav, 0.5f, qk::ATTN_NORM);
			// self.frame = self.frame + self.walkframe;
		}
	}
	t0 = QI (self->frame + self->walkframe);
	self.set (&qfields::frame, QF (t0));
	// self.walkframe = self.walkframe + 1;
	self.set (&qfields::walkframe, self->walkframe + 1.0f);
	// };
}

// hip_decoy.qc:81
void setup_decoy (Ent decoy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setup_decoy);
	int pl;
	// decoy.classname = "monster_decoy";
	decoy.set (&qfields::classname, qstr::monster_decoy);
	// setmodel(decoy, "progs/player.mdl");
	bi::setmodel (decoy, qstr::progs_player_mdl);
	// setsize(decoy, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (decoy, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	// decoy.view_ofs = '0 0 22';
	decoy.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	// decoy.solid = SOLID_SLIDEBOX;
	decoy.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// decoy.movetype = MOVETYPE_STEP;
	decoy.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// decoy.health = 3000000;
	decoy.set (&qfields::health, 3000000.0f);
	// decoy.th_stand = decoy_stand1;
	decoy.set (&qfields::th_stand, G->decoy_stand1);
	// decoy.th_walk = decoy_walk1;
	decoy.set (&qfields::th_walk, G->decoy_walk1);
	// decoy.th_run = decoy_walk1;
	decoy.set (&qfields::th_run, G->decoy_walk1);
	// decoy.th_missile = decoy_stand1;
	decoy.set (&qfields::th_missile, G->decoy_stand1);
	// decoy.th_pain = decoy_stand1_pain;
	decoy.set (&qfields::th_pain, G->decoy_stand1_pain);
	// decoy.th_die = decoy_stand1;
	decoy.set (&qfields::th_die, G->decoy_stand1);
	// pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// decoy.colormap = pl.colormap;
	decoy.set (&qfields::colormap, E (pl)->colormap);
	// };
}

/*QUAKED monster_decoy (1 0 0) (-16 -16 -24) (16 16 40)
*/
// hip_decoy.qc:108
void monster_decoy (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_decoy);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// setup_decoy(self);
	qc::setup_decoy (self);
	// walkmonster_start();
	qc::walkmonster_start (self);
	// total_monsters = total_monsters - 1;
	G->total_monsters = G->total_monsters - 1.0f;
	// };
}

// hip_decoy.qc:122
void become_decoy (game::Str targ, glm::vec3 orig)
{
	QCPP_VM ();
	const FnFrame frame (fnum::become_decoy);
	int decoy, t1, t2;
	// decoy = hipdecoy = spawn();
	G->hipdecoy = bi::spawn ();
	decoy = I (OFS_RETURN);
	// temp = self;
	// self = decoy;
	const SelfScope selfScope {Ent (decoy)};
	// setup_decoy(decoy);
	qc::setup_decoy (Ent (decoy));
	// setorigin(decoy, orig);
	bi::setorigin (Ent (decoy), orig);
	// decoy.origin = orig;
	Ent (decoy).set (&qfields::origin, orig);
	// decoy.target = targ;
	Ent (decoy).set (&qfields::target, targ);
	// decoy.takedamage = DAMAGE_AIM;
	Ent (decoy).set (&qfields::takedamage, qk::DAMAGE_AIM);
	// decoy.ideal_yaw = decoy.angles * '0 1 0';
	Ent (decoy).set (&qfields::ideal_yaw, qdot (E (decoy)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// if(!decoy.yaw_speed)
	if (!QI (E (decoy)->yaw_speed))
	{
		// decoy.yaw_speed = 20;
		Ent (decoy).set (&qfields::yaw_speed, 20.0f);
	}
	// decoy.use = monster_use;
	Ent (decoy).set (&qfields::use, G->monster_use);
	// decoy.flags = decoy.flags | FL_MONSTER;
	Ent (decoy).set (&qfields::flags, (float)((int)E (decoy)->flags | (int)qk::FL_MONSTER));
	// if(decoy.target != NULLSTR)
	if (QI (QCPP_SNE (E (decoy)->target, I (616))))
	{
		// decoy.goalentity = decoy.movetarget = find(world, targetname, decoy.target);
		Ent (decoy).set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (decoy)->target));
		Ent (decoy).set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		// decoy.ideal_yaw = vectoyaw(decoy.goalentity.origin - decoy.origin);
		Ent (decoy).set (&qfields::ideal_yaw, bi::vectoyaw (E (E (decoy)->goalentity)->origin - E (decoy)->origin));
		// if(!decoy.movetarget)
		if (!E (decoy)->movetarget)
		{
			// dprint("Monster can't find target at ");
			bi::dprint (qstr::monster_can_t_find_target_at);
			// dprint(vtos(decoy.origin));
			bi::dprint (bi::vtos (E (decoy)->origin));
			// dprint("\n");
			bi::dprint (qstr::nl);
		}
		// if(decoy.movetarget.classname == "path_corner")
		if (QCPP_SEQ (E (E (decoy)->movetarget)->classname, qstr::path_corner))
		{
			// decoy.th_walk();
			QCALLD (E (decoy)->th_walk);
			// else
			// decoy.pausetime = 99999999;
		}
		else
		{
			Ent (decoy).set (&qfields::pausetime, 100000000.0f);
			// decoy.th_stand();
		}
		QCALLD (E (decoy)->th_stand);
		// else
		// decoy.pausetime = 99999999;
	}
	else
	{
		Ent (decoy).set (&qfields::pausetime, 100000000.0f);
		// decoy.th_stand();
		QCALLD (E (decoy)->th_stand);
		// decoy.nextthink = decoy.nextthink + random()*0.5;
	}
	t1 = QI (E (decoy)->nextthink);
	t2 = QI (qbi::random () * 0.5f);
	t1 = QI (QF (t1) + QF (t2));
	Ent (decoy).set (&qfields::nextthink, QF (t1));
	// self = temp;
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_hip_decoy[] = {
	// hip_decoy.qc:30
	{fnum::decoy_stand1, 17, fnum::decoy_stand1, decoy_stand1_act}, // $axstnd1

	// hip_decoy.qc:46
	{fnum::decoy_walk1, 6, fnum::decoy_walk1, decoy_walk1_act}, // $rockrun1
};
// clang-format on
extern const game::FrameTable hip_decoy_frames {frames_hip_decoy, (int)Q_COUNTOF (frames_hip_decoy)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void decoy_stand1_pain ()
{
	float* const qg = qcvm->globals;
	qc::decoy_stand1_pain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void setup_decoy ()
{
	float* const qg = qcvm->globals;
	qc::setup_decoy (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void monster_decoy ()
{
	float* const qg = qcvm->globals;
	qc::monster_decoy (game::self ());
	QCPP_DONEG ();
}
void become_decoy ()
{
	float* const qg = qcvm->globals;
	qc::become_decoy (game::Str (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
} // namespace qct
