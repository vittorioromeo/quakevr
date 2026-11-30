// rogue_pendulum.cpp -- the game code of QuakeC's rogue_pendulum.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_y = 17;
constexpr int velocity_x = 16;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int error = 9;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_pendulum.qc:19
void pend_swing1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing1, 5);
	const Ent self = game::self ();
	// void() pend_swing1   =[ $frame1,  pend_swing2  ]
	QCPP_STATE(0.0f, G->pend_swing2);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -176 48', '8 -120 128');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -176.0f, 48.0f), glm::vec3(8.0f, -120.0f, 128.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-176 -8 48', '-120 8 128');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-176.0f, -8.0f, 48.0f), glm::vec3(-120.0f, 8.0f, 128.0f));
	}
	// self.nextthink = time + 0.17;
	self.set (&qfields::nextthink, G->time + 0.170000002f);
	// impactVelocity = 1;
	G->impactVelocity = 1.0f;
	// };
}

// rogue_pendulum.qc:30
void pend_swing2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing2, 5);
	const Ent self = game::self ();
	// void() pend_swing2   =[ $frame2,  pend_swing3  ]
	QCPP_STATE(1.0f, G->pend_swing3);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -172 12', '8 -112 88');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -172.0f, 12.0f), glm::vec3(8.0f, -112.0f, 88.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-172 -8 12', '-112 8 88');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-172.0f, -8.0f, 12.0f), glm::vec3(-112.0f, 8.0f, 88.0f));
	}
	// self.nextthink = time + 0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// rogue_pendulum.qc:40
void pend_swing3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing3, 5);
	const Ent self = game::self ();
	// void() pend_swing3   =[ $frame3,  pend_swing4  ]
	QCPP_STATE(2.0f, G->pend_swing4);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -160 -22', '8 -96 50');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -160.0f, -22.0f), glm::vec3(8.0f, -96.0f, 50.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-160 -8 -22', '-96 8 50');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-160.0f, -8.0f, -22.0f), glm::vec3(-96.0f, 8.0f, 50.0f));
	}
	// self.nextthink = time + 0.13;
	self.set (&qfields::nextthink, G->time + 0.129999995f);
	// };
}

// rogue_pendulum.qc:50
void pend_swing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing4, 7);
	const Ent self = game::self ();
	// void() pend_swing4   =[ $frame4,  pend_swing5  ]
	QCPP_STATE(3.0f, G->pend_swing5);
	// sound(self, CHAN_AUTO, "pendulum/swing.wav", 0.5, ATTN_NORM);
	qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(62487, "pendulum/swing.wav"), 0.5f, G->TRUE_);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -138 -51', '8 -70 17');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -138.0f, -51.0f), glm::vec3(8.0f, -70.0f, 17.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-138 -8 -51', '-70 8 17');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-138.0f, -8.0f, -51.0f), glm::vec3(-70.0f, 8.0f, 17.0f));
	}
	// self.nextthink = time + 0.11;
	self.set (&qfields::nextthink, G->time + 0.109999999f);
	// };
}

// rogue_pendulum.qc:62
void pend_swing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing5, 5);
	const Ent self = game::self ();
	// void() pend_swing5   =[ $frame5,  pend_swing6  ]
	QCPP_STATE(4.0f, G->pend_swing6);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -110 -72', '8 -38 -8');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -110.0f, -72.0f), glm::vec3(8.0f, -38.0f, -8.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-110 -8 -72', '-38 8 -8');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-110.0f, -8.0f, -72.0f), glm::vec3(-38.0f, 8.0f, -8.0f));
	}
	// self.nextthink = time + 0.09;
	self.set (&qfields::nextthink, G->time + 0.0900000036f);
	// };
}

// rogue_pendulum.qc:72
void pend_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing6, 5);
	const Ent self = game::self ();
	// void() pend_swing6   =[ $frame6,  pend_swing7  ]
	QCPP_STATE(5.0f, G->pend_swing7);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -76 -83', '8 0 -23');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -76.0f, -83.0f), glm::vec3(8.0f, 0.0f, -23.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-76 -8 -83', '0 8 -23');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-76.0f, -8.0f, -83.0f), glm::vec3(0.0f, 8.0f, -23.0f));
	}
	// self.nextthink = time + 0.07;
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
	// };
}

// rogue_pendulum.qc:82
void pend_swing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing7, 5);
	const Ent self = game::self ();
	// void() pend_swing7   =[ $frame7,  pend_swing8  ]
	QCPP_STATE(6.0f, G->pend_swing8);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -40 -88', '8 40 -32');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -40.0f, -88.0f), glm::vec3(8.0f, 40.0f, -32.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-40 -8 -88', '40 8 -32');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-40.0f, -8.0f, -88.0f), glm::vec3(40.0f, 8.0f, -32.0f));
	}
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// rogue_pendulum.qc:92
void pend_swing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing8, 5);
	const Ent self = game::self ();
	// void() pend_swing8   =[ $frame8,  pend_swing9  ]
	QCPP_STATE(7.0f, G->pend_swing9);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 0 -83', '8 76 -23');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 0.0f, -83.0f), glm::vec3(8.0f, 76.0f, -23.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '0 -8 -83', '76 8 -23');
		QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, -8.0f, -83.0f), glm::vec3(76.0f, 8.0f, -23.0f));
	}
	// self.nextthink = time + 0.07;
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
	// };
}

// rogue_pendulum.qc:102
void pend_swing9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing9, 5);
	const Ent self = game::self ();
	// void() pend_swing9   =[ $frame9,  pend_swing10 ]
	QCPP_STATE(8.0f, G->pend_swing10);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 38 -72', '8 100 -8');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 38.0f, -72.0f), glm::vec3(8.0f, 100.0f, -8.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '38 -8 -72', '100 8 -8');
		QBUILTIN(qb::setsize, G->self, glm::vec3(38.0f, -8.0f, -72.0f), glm::vec3(100.0f, 8.0f, -8.0f));
	}
	// self.nextthink = time + 0.09;
	self.set (&qfields::nextthink, G->time + 0.0900000036f);
	// };
}

// rogue_pendulum.qc:112
void pend_swing10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing10, 5);
	const Ent self = game::self ();
	// void() pend_swing10  =[ $frame10, pend_swing11 ]
	QCPP_STATE(9.0f, G->pend_swing11);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 70 -51', '8 138 17');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 70.0f, -51.0f), glm::vec3(8.0f, 138.0f, 17.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '70 -8 -51', '138 8 17');
		QBUILTIN(qb::setsize, G->self, glm::vec3(70.0f, -8.0f, -51.0f), glm::vec3(138.0f, 8.0f, 17.0f));
	}
	// self.nextthink = time + 0.11;
	self.set (&qfields::nextthink, G->time + 0.109999999f);
	// };
}

// rogue_pendulum.qc:122
void pend_swing11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing11, 5);
	const Ent self = game::self ();
	// void() pend_swing11  =[ $frame11, pend_swing12 ]
	QCPP_STATE(10.0f, G->pend_swing12);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 96 -22', '8 160 50');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 96.0f, -22.0f), glm::vec3(8.0f, 160.0f, 50.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '96 -8 -22', '160 8 50');
		QBUILTIN(qb::setsize, G->self, glm::vec3(96.0f, -8.0f, -22.0f), glm::vec3(160.0f, 8.0f, 50.0f));
	}
	// self.nextthink = time + 0.13;
	self.set (&qfields::nextthink, G->time + 0.129999995f);
	// };
}

// rogue_pendulum.qc:132
void pend_swing12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing12, 5);
	const Ent self = game::self ();
	// void() pend_swing12  =[ $frame12, pend_swing13 ]
	QCPP_STATE(11.0f, G->pend_swing13);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 112 12', '8 172 88');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 112.0f, 12.0f), glm::vec3(8.0f, 172.0f, 88.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '112 -8 12', '172 8 88');
		QBUILTIN(qb::setsize, G->self, glm::vec3(112.0f, -8.0f, 12.0f), glm::vec3(172.0f, 8.0f, 88.0f));
	}
	// self.nextthink = time + 0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// rogue_pendulum.qc:142
void pend_swing13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing13, 5);
	const Ent self = game::self ();
	// void() pend_swing13  =[ $frame13, pend_swing14 ]
	QCPP_STATE(12.0f, G->pend_swing14);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 120 48', '8 176 128');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 120.0f, 48.0f), glm::vec3(8.0f, 176.0f, 128.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '120 -8 48', '176 8 128');
		QBUILTIN(qb::setsize, G->self, glm::vec3(120.0f, -8.0f, 48.0f), glm::vec3(176.0f, 8.0f, 128.0f));
	}
	// self.nextthink = time + 0.17;
	self.set (&qfields::nextthink, G->time + 0.170000002f);
	// };
}

// rogue_pendulum.qc:152
void pend_swing14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing14, 5);
	const Ent self = game::self ();
	// void() pend_swing14  =[ $frame13, pend_swing15 ]
	QCPP_STATE(12.0f, G->pend_swing15);
	// self.nextthink = time + 0.17;
	self.set (&qfields::nextthink, G->time + 0.170000002f);
	// };
}

// rogue_pendulum.qc:159
void pend_swing15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing15, 5);
	const Ent self = game::self ();
	// void() pend_swing15  =[ $frame12, pend_swing16 ]
	QCPP_STATE(11.0f, G->pend_swing16);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 112 12', '8 172 88');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 112.0f, 12.0f), glm::vec3(8.0f, 172.0f, 88.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '112 -8 12', '172 8 88');
		QBUILTIN(qb::setsize, G->self, glm::vec3(112.0f, -8.0f, 12.0f), glm::vec3(172.0f, 8.0f, 88.0f));
	}
	// self.nextthink = time + 0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// impactVelocity = -1;
	G->impactVelocity = -1.0f;
	// };
}

// rogue_pendulum.qc:170
void pend_swing16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing16, 5);
	const Ent self = game::self ();
	// void() pend_swing16  =[ $frame11, pend_swing17 ]
	QCPP_STATE(10.0f, G->pend_swing17);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 96 -22', '8 160 50');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 96.0f, -22.0f), glm::vec3(8.0f, 160.0f, 50.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '96 -8 -22', '160 8 50');
		QBUILTIN(qb::setsize, G->self, glm::vec3(96.0f, -8.0f, -22.0f), glm::vec3(160.0f, 8.0f, 50.0f));
	}
	// self.nextthink = time + 0.13;
	self.set (&qfields::nextthink, G->time + 0.129999995f);
	// };
}

// rogue_pendulum.qc:180
void pend_swing17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing17, 7);
	const Ent self = game::self ();
	// void() pend_swing17  =[ $frame10, pend_swing18 ]
	QCPP_STATE(9.0f, G->pend_swing18);
	// sound(self, CHAN_AUTO, "pendulum/swing.wav", 0.5, ATTN_NORM);
	qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(62487, "pendulum/swing.wav"), 0.5f, G->TRUE_);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 70 -51', '8 138 17');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 70.0f, -51.0f), glm::vec3(8.0f, 138.0f, 17.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '70 -8 -51', '138 8 17');
		QBUILTIN(qb::setsize, G->self, glm::vec3(70.0f, -8.0f, -51.0f), glm::vec3(138.0f, 8.0f, 17.0f));
	}
	// self.nextthink = time + 0.11;
	self.set (&qfields::nextthink, G->time + 0.109999999f);
	// };
}

// rogue_pendulum.qc:192
void pend_swing18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing18, 5);
	const Ent self = game::self ();
	// void() pend_swing18  =[ $frame9,  pend_swing19 ]
	QCPP_STATE(8.0f, G->pend_swing19);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 38 -72', '8 100 -8');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 38.0f, -72.0f), glm::vec3(8.0f, 100.0f, -8.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '38 -8 -72', '100 8 -8');
		QBUILTIN(qb::setsize, G->self, glm::vec3(38.0f, -8.0f, -72.0f), glm::vec3(100.0f, 8.0f, -8.0f));
	}
	// self.nextthink = time + 0.09;
	self.set (&qfields::nextthink, G->time + 0.0900000036f);
	// };
}

// rogue_pendulum.qc:202
void pend_swing19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing19, 5);
	const Ent self = game::self ();
	// void() pend_swing19  =[ $frame8,  pend_swing20 ]
	QCPP_STATE(7.0f, G->pend_swing20);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 0 -83', '8 76 -23');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, 0.0f, -83.0f), glm::vec3(8.0f, 76.0f, -23.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '0 -8 -83', '76 8 -23');
		QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, -8.0f, -83.0f), glm::vec3(76.0f, 8.0f, -23.0f));
	}
	// self.nextthink = time + 0.07;
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
	// };
}

// rogue_pendulum.qc:212
void pend_swing20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing20, 5);
	const Ent self = game::self ();
	// void() pend_swing20  =[ $frame7,  pend_swing21 ]
	QCPP_STATE(6.0f, G->pend_swing21);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -40 -88', '8 40 -32');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -40.0f, -88.0f), glm::vec3(8.0f, 40.0f, -32.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-40 -8 -88', '40 8 -32');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-40.0f, -8.0f, -88.0f), glm::vec3(40.0f, 8.0f, -32.0f));
	}
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// rogue_pendulum.qc:222
void pend_swing21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing21, 5);
	const Ent self = game::self ();
	// void() pend_swing21  =[ $frame6,  pend_swing22 ]
	QCPP_STATE(5.0f, G->pend_swing22);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -76 -83', '8 0 -23');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -76.0f, -83.0f), glm::vec3(8.0f, 0.0f, -23.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-76 -8 -83', '0 8 -23');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-76.0f, -8.0f, -83.0f), glm::vec3(0.0f, 8.0f, -23.0f));
	}
	// self.nextthink = time + 0.07;
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
	// };
}

// rogue_pendulum.qc:232
void pend_swing22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing22, 5);
	const Ent self = game::self ();
	// void() pend_swing22  =[ $frame5,  pend_swing23 ]
	QCPP_STATE(4.0f, G->pend_swing23);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -110 -72', '8 -28 -8');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -110.0f, -72.0f), glm::vec3(8.0f, -28.0f, -8.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-110 -8 -72', '-28 8 -8');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-110.0f, -8.0f, -72.0f), glm::vec3(-28.0f, 8.0f, -8.0f));
	}
	// self.nextthink = time + 0.09;
	self.set (&qfields::nextthink, G->time + 0.0900000036f);
	// };
}

// rogue_pendulum.qc:242
void pend_swing23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing23, 5);
	const Ent self = game::self ();
	// void() pend_swing23  =[ $frame4,  pend_swing24 ]
	QCPP_STATE(3.0f, G->pend_swing24);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -172 -51', '8 -70 17');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -172.0f, -51.0f), glm::vec3(8.0f, -70.0f, 17.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-172 -8 -51', '-70 8 17');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-172.0f, -8.0f, -51.0f), glm::vec3(-70.0f, 8.0f, 17.0f));
	}
	// self.nextthink = time + 0.11;
	self.set (&qfields::nextthink, G->time + 0.109999999f);
	// };
}

// rogue_pendulum.qc:252
void pend_swing24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing24, 5);
	const Ent self = game::self ();
	// void() pend_swing24  =[ $frame3,  pend_swing25 ]
	QCPP_STATE(2.0f, G->pend_swing25);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -160 -22', '8 -96 50');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -160.0f, -22.0f), glm::vec3(8.0f, -96.0f, 50.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-160 -8 -22', '-96 8 50');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-160.0f, -8.0f, -22.0f), glm::vec3(-96.0f, 8.0f, 50.0f));
	}
	// self.nextthink = time + 0.13;
	self.set (&qfields::nextthink, G->time + 0.129999995f);
	// };
}

// rogue_pendulum.qc:262
void pend_swing25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing25, 5);
	const Ent self = game::self ();
	// void() pend_swing25  =[ $frame2,  pend_swing26 ]
	QCPP_STATE(1.0f, G->pend_swing26);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -172 12', '8 -112 88');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -172.0f, 12.0f), glm::vec3(8.0f, -112.0f, 88.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-172 -8 12', '-112 8 88');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-172.0f, -8.0f, 12.0f), glm::vec3(-112.0f, 8.0f, 88.0f));
	}
	// self.nextthink = time + 0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// rogue_pendulum.qc:272
void pend_swing26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_swing26, 5);
	const Ent self = game::self ();
	// void() pend_swing26  =[ $frame1,  pend_swing1  ]
	QCPP_STATE(0.0f, G->pend_swing1);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -176 48', '8 -120 128');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -176.0f, 48.0f), glm::vec3(8.0f, -120.0f, 128.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-176 -8 48', '-120 8 128');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-176.0f, -8.0f, 48.0f), glm::vec3(-120.0f, 8.0f, 128.0f));
	}
	// self.nextthink = time + 0.17;
	self.set (&qfields::nextthink, G->time + 0.170000002f);
	// };
}

// rogue_pendulum.qc:284
void pend_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_touch, 3);
	// if(other.health < 1 || other.takedamage == DAMAGE_NO)
	if (E(G->other)->health < 1.0f || E(G->other)->takedamage == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// if(self.attack_finished < time)
	if (E(G->self)->attack_finished < G->time)
	{
		// sound(self, CHAN_VOICE, "pendulum/hit.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55863, "pendulum/hit.wav"), 1.0f, G->TRUE_);
		// self.attack_finished = time + 1;
		game::self ().set (&qfields::attack_finished, G->time + 1.0f);
	}
	// T_Damage(other, self, self, self.currentammo);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->currentammo);
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// other.velocity_y = impactVelocity * -250;
		QSETF(G->other, fld::velocity_y, 388976, G->impactVelocity * -250.0f);
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// other.velocity_x = impactVelocity * 250;
		QSETF(G->other, fld::velocity_x, 388984, G->impactVelocity * 250.0f);
	}
	// other.velocity_z = 200;
	QSETF(G->other, fld::velocity_z, 388986, 200.0f);
	// SpawnMeatSpray (other.origin, other.velocity);
	qc::SpawnMeatSpray(E(G->other)->origin, E(G->other)->velocity);
	// };
}

// rogue_pendulum.qc:316
void pend_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pend_use, 7);
	const Ent self = game::self ();
	// self.nextthink = time + self.delay;
	self.set (&qfields::nextthink, G->time + self->delay);
	// self.think = pend_swing1;
	self.set (&qfields::think, G->pend_swing1);
	// };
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
void pendulum ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::pendulum, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/pendulum.mdl", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62621, "progs/pendulum.mdl"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// precache_model("progs/pendulum.mdl");
	QBUILTIN(qb::precache_model, QSTR(62621, "progs/pendulum.mdl"));
	// precache_sound("pendulum/swing.wav");
	QBUILTIN(qb::precache_sound, QSTR(62487, "pendulum/swing.wav"));
	// precache_sound("pendulum/hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55863, "pendulum/hit.wav"));
	// setmodel(self, "progs/pendulum.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62621, "progs/pendulum.mdl"));
	// if(!self.spawnflags)
	if (!QI(self->spawnflags))
	{
		// self.spawnflags = self.spawnflags + PEND_Y;
		self.set (&qfields::spawnflags, self->spawnflags + G->VR_ATT_DAGGER_);
	}
	// if(self.spawnflags & PEND_Y)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-8 -24 -100', '8 24 100');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -24.0f, -100.0f), glm::vec3(8.0f, 24.0f, 100.0f));
		// self.angles = '0 0 0';
		self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.v_angle = '0 0 0';
		self.set (&qfields::v_angle, glm::vec3(0.0f, 0.0f, 0.0f));
		// else if(self.spawnflags & PEND_X)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setsize(self, '-24 -8 -100', '24 8 100');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-24.0f, -8.0f, -100.0f), glm::vec3(24.0f, 8.0f, 100.0f));
		// self.angles = '0 270 0';
		self.set (&qfields::angles, glm::vec3(0.0f, 270.0f, 0.0f));
		// self.v_angle = '0 270 0';
		self.set (&qfields::v_angle, glm::vec3(0.0f, 270.0f, 0.0f));
		// else
		// error ("ERROR: Unimplemented Pendulum Type (pendulum.qc)");
	}
	else
	{
		QBUILTIN(qb::error, QSTR(62634, "ERROR: Unimplemented Pendulum Type (pendulum.qc)"));
		// if(!self.currentammo)
	}
	if (!QI(self->currentammo))
	{
		// self.currentammo = 5;
		self.set (&qfields::currentammo, 5.0f);
	}
	// if(!self.delay)
	if (!QI(self->delay))
	{
		// self.delay = 1;
		self.set (&qfields::delay, 1.0f);
	}
	// impactVelocity = 0;
	G->impactVelocity = 0.0f;
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.touch = pend_touch;
	self.set (&qfields::touch, G->pend_touch);
	// if(self.spawnflags & PEND_TRG)
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.use = pend_use;
		self.set (&qfields::use, G->pend_use);
		// };
		return;
	}
	// self.nextthink = time + self.delay;
	self.set (&qfields::nextthink, G->time + self->delay);
	// self.think = pend_swing1;
	self.set (&qfields::think, G->pend_swing1);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void pend_swing1 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing1 ();
	QCPP_DONEG();
}
void pend_swing2 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing2 ();
	QCPP_DONEG();
}
void pend_swing3 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing3 ();
	QCPP_DONEG();
}
void pend_swing4 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing4 ();
	QCPP_DONEG();
}
void pend_swing5 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing5 ();
	QCPP_DONEG();
}
void pend_swing6 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing6 ();
	QCPP_DONEG();
}
void pend_swing7 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing7 ();
	QCPP_DONEG();
}
void pend_swing8 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing8 ();
	QCPP_DONEG();
}
void pend_swing9 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing9 ();
	QCPP_DONEG();
}
void pend_swing10 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing10 ();
	QCPP_DONEG();
}
void pend_swing11 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing11 ();
	QCPP_DONEG();
}
void pend_swing12 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing12 ();
	QCPP_DONEG();
}
void pend_swing13 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing13 ();
	QCPP_DONEG();
}
void pend_swing14 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing14 ();
	QCPP_DONEG();
}
void pend_swing15 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing15 ();
	QCPP_DONEG();
}
void pend_swing16 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing16 ();
	QCPP_DONEG();
}
void pend_swing17 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing17 ();
	QCPP_DONEG();
}
void pend_swing18 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing18 ();
	QCPP_DONEG();
}
void pend_swing19 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing19 ();
	QCPP_DONEG();
}
void pend_swing20 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing20 ();
	QCPP_DONEG();
}
void pend_swing21 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing21 ();
	QCPP_DONEG();
}
void pend_swing22 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing22 ();
	QCPP_DONEG();
}
void pend_swing23 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing23 ();
	QCPP_DONEG();
}
void pend_swing24 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing24 ();
	QCPP_DONEG();
}
void pend_swing25 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing25 ();
	QCPP_DONEG();
}
void pend_swing26 ()
{
	float *const qg = qcvm->globals;
	qc::pend_swing26 ();
	QCPP_DONEG();
}
void pend_touch ()
{
	float *const qg = qcvm->globals;
	qc::pend_touch ();
	QCPP_DONEG();
}
void pend_use ()
{
	float *const qg = qcvm->globals;
	qc::pend_use ();
	QCPP_DONEG();
}
void pendulum ()
{
	float *const qg = qcvm->globals;
	qc::pendulum ();
	QCPP_DONEG();
}
} // namespace qct
