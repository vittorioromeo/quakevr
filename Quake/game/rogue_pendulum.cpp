// rogue_pendulum.cpp -- the game code of QuakeC's rogue_pendulum.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_pendulum.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int velocity_y = 17;
constexpr int velocity_x = 16;
constexpr int velocity_z = 18;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int pend_swing1 = 7965;
constexpr int pend_swing2 = 7966;
constexpr int pend_swing3 = 7967;
constexpr int pend_swing4 = 7968;
constexpr int pend_swing5 = 7969;
constexpr int pend_swing6 = 7970;
constexpr int pend_swing7 = 7971;
constexpr int pend_swing8 = 7972;
constexpr int pend_swing9 = 7973;
constexpr int pend_swing10 = 7974;
constexpr int pend_swing11 = 7975;
constexpr int pend_swing12 = 7976;
constexpr int pend_swing13 = 7977;
constexpr int pend_swing14 = 7978;
constexpr int pend_swing15 = 7979;
constexpr int pend_swing16 = 7980;
constexpr int pend_swing17 = 7981;
constexpr int pend_swing18 = 7982;
constexpr int pend_swing19 = 7983;
constexpr int pend_swing20 = 7984;
constexpr int pend_swing21 = 7985;
constexpr int pend_swing22 = 7986;
constexpr int pend_swing23 = 7987;
constexpr int pend_swing24 = 7988;
constexpr int pend_swing25 = 7989;
constexpr int pend_swing26 = 7990;
constexpr int pend_touch = 7991;
constexpr int pend_use = 7992;
constexpr int pendulum = 7993;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm error_unimplemented_pendulum_type {62634}; // "ERROR: Unimplemented Pendulum Type (pendulum.qc)"
constexpr game::StrImm pendulum_hit_wav {55863}; // "pendulum/hit.wav"
constexpr game::StrImm pendulum_swing_wav {62487}; // "pendulum/swing.wav"
constexpr game::StrImm progs_pendulum_mdl {62621}; // "progs/pendulum.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_pendulum.qc:19
static void pend_swing1_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing1   =[ $frame1,  pend_swing2  ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -176.0f, 48.0f), glm::vec3 (8.0f, -120.0f, 128.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-176.0f, -8.0f, 48.0f), glm::vec3 (-120.0f, 8.0f, 128.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.170000002f);
	G->impactVelocity = 1.0f;
}

// rogue_pendulum.qc:30
static void pend_swing2_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing2   =[ $frame2,  pend_swing3  ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -172.0f, 12.0f), glm::vec3 (8.0f, -112.0f, 88.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-172.0f, -8.0f, 12.0f), glm::vec3 (-112.0f, 8.0f, 88.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_pendulum.qc:40
static void pend_swing3_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing3   =[ $frame3,  pend_swing4  ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -160.0f, -22.0f), glm::vec3 (8.0f, -96.0f, 50.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-160.0f, -8.0f, -22.0f), glm::vec3 (-96.0f, 8.0f, 50.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.129999995f);
}

// rogue_pendulum.qc:50
static void pend_swing4_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing4   =[ $frame4,  pend_swing5  ]
	qc::sound (self, qk::CHAN_AUTO, qstr::pendulum_swing_wav, 0.5f, qk::ATTN_NORM);
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -138.0f, -51.0f), glm::vec3 (8.0f, -70.0f, 17.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-138.0f, -8.0f, -51.0f), glm::vec3 (-70.0f, 8.0f, 17.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.109999999f);
}

// rogue_pendulum.qc:62
static void pend_swing5_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing5   =[ $frame5,  pend_swing6  ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -110.0f, -72.0f), glm::vec3 (8.0f, -38.0f, -8.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-110.0f, -8.0f, -72.0f), glm::vec3 (-38.0f, 8.0f, -8.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0900000036f);
}

// rogue_pendulum.qc:72
static void pend_swing6_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing6   =[ $frame6,  pend_swing7  ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -76.0f, -83.0f), glm::vec3 (8.0f, 0.0f, -23.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-76.0f, -8.0f, -83.0f), glm::vec3 (0.0f, 8.0f, -23.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
}

// rogue_pendulum.qc:82
static void pend_swing7_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing7   =[ $frame7,  pend_swing8  ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -40.0f, -88.0f), glm::vec3 (8.0f, 40.0f, -32.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-40.0f, -8.0f, -88.0f), glm::vec3 (40.0f, 8.0f, -32.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_pendulum.qc:92
static void pend_swing8_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing8   =[ $frame8,  pend_swing9  ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 0.0f, -83.0f), glm::vec3 (8.0f, 76.0f, -23.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (0.0f, -8.0f, -83.0f), glm::vec3 (76.0f, 8.0f, -23.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
}

// rogue_pendulum.qc:102
static void pend_swing9_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing9   =[ $frame9,  pend_swing10 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 38.0f, -72.0f), glm::vec3 (8.0f, 100.0f, -8.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (38.0f, -8.0f, -72.0f), glm::vec3 (100.0f, 8.0f, -8.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0900000036f);
}

// rogue_pendulum.qc:112
static void pend_swing10_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing10  =[ $frame10, pend_swing11 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 70.0f, -51.0f), glm::vec3 (8.0f, 138.0f, 17.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (70.0f, -8.0f, -51.0f), glm::vec3 (138.0f, 8.0f, 17.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.109999999f);
}

// rogue_pendulum.qc:122
static void pend_swing11_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing11  =[ $frame11, pend_swing12 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 96.0f, -22.0f), glm::vec3 (8.0f, 160.0f, 50.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (96.0f, -8.0f, -22.0f), glm::vec3 (160.0f, 8.0f, 50.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.129999995f);
}

// rogue_pendulum.qc:132
static void pend_swing12_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing12  =[ $frame12, pend_swing13 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 112.0f, 12.0f), glm::vec3 (8.0f, 172.0f, 88.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (112.0f, -8.0f, 12.0f), glm::vec3 (172.0f, 8.0f, 88.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_pendulum.qc:142
static void pend_swing13_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing13  =[ $frame13, pend_swing14 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 120.0f, 48.0f), glm::vec3 (8.0f, 176.0f, 128.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (120.0f, -8.0f, 48.0f), glm::vec3 (176.0f, 8.0f, 128.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.170000002f);
}

// rogue_pendulum.qc:159
static void pend_swing15_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing15  =[ $frame12, pend_swing16 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 112.0f, 12.0f), glm::vec3 (8.0f, 172.0f, 88.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (112.0f, -8.0f, 12.0f), glm::vec3 (172.0f, 8.0f, 88.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	G->impactVelocity = -1.0f;
}

// rogue_pendulum.qc:170
static void pend_swing16_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing16  =[ $frame11, pend_swing17 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 96.0f, -22.0f), glm::vec3 (8.0f, 160.0f, 50.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (96.0f, -8.0f, -22.0f), glm::vec3 (160.0f, 8.0f, 50.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.129999995f);
}

// rogue_pendulum.qc:180
static void pend_swing17_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing17  =[ $frame10, pend_swing18 ]
	qc::sound (self, qk::CHAN_AUTO, qstr::pendulum_swing_wav, 0.5f, qk::ATTN_NORM);
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 70.0f, -51.0f), glm::vec3 (8.0f, 138.0f, 17.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (70.0f, -8.0f, -51.0f), glm::vec3 (138.0f, 8.0f, 17.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.109999999f);
}

// rogue_pendulum.qc:192
static void pend_swing18_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing18  =[ $frame9,  pend_swing19 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 38.0f, -72.0f), glm::vec3 (8.0f, 100.0f, -8.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (38.0f, -8.0f, -72.0f), glm::vec3 (100.0f, 8.0f, -8.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0900000036f);
}

// rogue_pendulum.qc:202
static void pend_swing19_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing19  =[ $frame8,  pend_swing20 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, 0.0f, -83.0f), glm::vec3 (8.0f, 76.0f, -23.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (0.0f, -8.0f, -83.0f), glm::vec3 (76.0f, 8.0f, -23.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
}

// rogue_pendulum.qc:212
static void pend_swing20_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing20  =[ $frame7,  pend_swing21 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -40.0f, -88.0f), glm::vec3 (8.0f, 40.0f, -32.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-40.0f, -8.0f, -88.0f), glm::vec3 (40.0f, 8.0f, -32.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_pendulum.qc:222
static void pend_swing21_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing21  =[ $frame6,  pend_swing22 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -76.0f, -83.0f), glm::vec3 (8.0f, 0.0f, -23.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-76.0f, -8.0f, -83.0f), glm::vec3 (0.0f, 8.0f, -23.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
}

// rogue_pendulum.qc:232
static void pend_swing22_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing22  =[ $frame5,  pend_swing23 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -110.0f, -72.0f), glm::vec3 (8.0f, -28.0f, -8.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-110.0f, -8.0f, -72.0f), glm::vec3 (-28.0f, 8.0f, -8.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.0900000036f);
}

// rogue_pendulum.qc:242
static void pend_swing23_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing23  =[ $frame4,  pend_swing24 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -172.0f, -51.0f), glm::vec3 (8.0f, -70.0f, 17.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-172.0f, -8.0f, -51.0f), glm::vec3 (-70.0f, 8.0f, 17.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.109999999f);
}

// rogue_pendulum.qc:252
static void pend_swing24_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing24  =[ $frame3,  pend_swing25 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -160.0f, -22.0f), glm::vec3 (8.0f, -96.0f, 50.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-160.0f, -8.0f, -22.0f), glm::vec3 (-96.0f, 8.0f, 50.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.129999995f);
}

// rogue_pendulum.qc:262
static void pend_swing25_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing25  =[ $frame2,  pend_swing26 ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -172.0f, 12.0f), glm::vec3 (8.0f, -112.0f, 88.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-172.0f, -8.0f, 12.0f), glm::vec3 (-112.0f, 8.0f, 88.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// rogue_pendulum.qc:272
static void pend_swing26_act (Ent self)
{
	QCPP_VM ();
	// void() pend_swing26  =[ $frame1,  pend_swing1  ]
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -176.0f, 48.0f), glm::vec3 (8.0f, -120.0f, 128.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-176.0f, -8.0f, 48.0f), glm::vec3 (-120.0f, 8.0f, 128.0f));
	}
	self.set (&qfields::nextthink, G->time + 0.170000002f);
}

// rogue_pendulum.qc:284
void pend_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_touch);
	if (E (G->other)->health < 1.0f || E (G->other)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	if (E (G->self)->attack_finished < G->time)
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::pendulum_hit_wav, 1.0f, qk::ATTN_NORM);
		game::self ().set (&qfields::attack_finished, G->time + 1.0f);
	}
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->currentammo);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		QSETF (G->other, fld::velocity_y, 388976, G->impactVelocity * -250.0f);
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		QSETF (G->other, fld::velocity_x, 388984, G->impactVelocity * 250.0f);
	}
	QSETF (G->other, fld::velocity_z, 388986, 200.0f);
	qc::SpawnMeatSpray (game::self (), E (G->other)->origin, E (G->other)->velocity);
}

// rogue_pendulum.qc:316
void pend_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_use);
	self.set (&qfields::nextthink, G->time + self->delay);
	self.set (&qfields::think, game::Fn (fnum::pend_swing1));
}

/*QUAKED pendulum (0 .5 .8) (-8 -24 -100) (8 24 100) PEND_X PEND_Y PEND_TRG
The Pendulum

Values:
delay - amount of time (in seconds) before starting swinging. default 1.
currentammo - amount of damage for each contact. default 5.

Directional Flags: Pendulum swings perpendicular to it's angle. (eg. A pendulum facing east will swing north/south).

Default: PEND_Y

The pendulum angle is set automatically depending on the PEND_ choice.

PEND_X - a pendulum hanging from the ceiling swinging parallel to the X axis.
PEND_Y - a pendulum hanging from the ceiling swinging parallel to the Y axis.

PEND_TRG - the pendulum must be triggered to start swinging. The delay value still affects the pendulum.
*/
// rogue_pendulum.qc:341
void pendulum (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::pendulum);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_pendulum_mdl, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	bi::precache_model (qstr::progs_pendulum_mdl);
	bi::precache_sound (qstr::pendulum_swing_wav);
	bi::precache_sound (qstr::pendulum_hit_wav);
	bi::setmodel (self, qstr::progs_pendulum_mdl);
	if (!QI (self->spawnflags))
	{
		self.set (&qfields::spawnflags, self->spawnflags + qk::PEND_Y);
	}
	if ((float)((int)self->spawnflags & (int)qk::PEND_Y) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-8.0f, -24.0f, -100.0f), glm::vec3 (8.0f, 24.0f, 100.0f));
		self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::v_angle, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::PEND_X) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (-24.0f, -8.0f, -100.0f), glm::vec3 (24.0f, 8.0f, 100.0f));
		self.set (&qfields::angles, glm::vec3 (0.0f, 270.0f, 0.0f));
		self.set (&qfields::v_angle, glm::vec3 (0.0f, 270.0f, 0.0f));
	}
	else
	{
		bi::error (qstr::error_unimplemented_pendulum_type);
	}
	if (!QI (self->currentammo))
	{
		self.set (&qfields::currentammo, 5.0f);
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 1.0f);
	}
	G->impactVelocity = 0.0f;
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::touch, game::Fn (fnum::pend_touch));
	if ((float)((int)self->spawnflags & (int)qk::PEND_TRG) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::pend_use));
		return;
	}
	self.set (&qfields::nextthink, G->time + self->delay);
	self.set (&qfields::think, game::Fn (fnum::pend_swing1));
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_pendulum[] = {
	// rogue_pendulum.qc:19
	{fnum::pend_swing1, 0, fnum::pend_swing2, pend_swing1_act}, // $frame1
	{fnum::pend_swing2, 1, fnum::pend_swing3, pend_swing2_act}, // $frame2
	{fnum::pend_swing3, 2, fnum::pend_swing4, pend_swing3_act}, // $frame3
	{fnum::pend_swing4, 3, fnum::pend_swing5, pend_swing4_act}, // $frame4
	{fnum::pend_swing5, 4, fnum::pend_swing6, pend_swing5_act}, // $frame5
	{fnum::pend_swing6, 5, fnum::pend_swing7, pend_swing6_act}, // $frame6
	{fnum::pend_swing7, 6, fnum::pend_swing8, pend_swing7_act}, // $frame7
	{fnum::pend_swing8, 7, fnum::pend_swing9, pend_swing8_act}, // $frame8
	{fnum::pend_swing9, 8, fnum::pend_swing10, pend_swing9_act}, // $frame9
	{fnum::pend_swing10, 9, fnum::pend_swing11, pend_swing10_act}, // $frame10
	{fnum::pend_swing11, 10, fnum::pend_swing12, pend_swing11_act}, // $frame11
	{fnum::pend_swing12, 11, fnum::pend_swing13, pend_swing12_act}, // $frame12
	{fnum::pend_swing13, 12, fnum::pend_swing14, pend_swing13_act}, // $frame13
	{fnum::pend_swing14, 12, fnum::pend_swing15, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.170000002f); }}, // $frame13
	{fnum::pend_swing15, 11, fnum::pend_swing16, pend_swing15_act}, // $frame12
	{fnum::pend_swing16, 10, fnum::pend_swing17, pend_swing16_act}, // $frame11
	{fnum::pend_swing17, 9, fnum::pend_swing18, pend_swing17_act}, // $frame10
	{fnum::pend_swing18, 8, fnum::pend_swing19, pend_swing18_act}, // $frame9
	{fnum::pend_swing19, 7, fnum::pend_swing20, pend_swing19_act}, // $frame8
	{fnum::pend_swing20, 6, fnum::pend_swing21, pend_swing20_act}, // $frame7
	{fnum::pend_swing21, 5, fnum::pend_swing22, pend_swing21_act}, // $frame6
	{fnum::pend_swing22, 4, fnum::pend_swing23, pend_swing22_act}, // $frame5
	{fnum::pend_swing23, 3, fnum::pend_swing24, pend_swing23_act}, // $frame4
	{fnum::pend_swing24, 2, fnum::pend_swing25, pend_swing24_act}, // $frame3
	{fnum::pend_swing25, 1, fnum::pend_swing26, pend_swing25_act}, // $frame2
	{fnum::pend_swing26, 0, fnum::pend_swing1, pend_swing26_act}, // $frame1
};
// clang-format on
extern const game::FrameTable rogue_pendulum_frames {frames_rogue_pendulum, (int)Q_COUNTOF (frames_rogue_pendulum)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
