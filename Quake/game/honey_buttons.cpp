// honey_buttons.cpp -- the game code of QuakeC's honey_buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "gview/honey_buttons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int button_disable = 8296;
constexpr int button_enable = 8297;
constexpr int trigger_buttonenabler_enable = 8298;
constexpr int trigger_buttonenabler_disable = 8299;
constexpr int trigger_buttonenabler_toggle = 8300;
constexpr int trigger_buttontoggle = 8301;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// honey_buttons.qc:4
void button_disable (int but)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_disable, 15);
	// but.state = STATE_DISABLED;
	Ent (but).set (&qfields::state, G->AID_LAVA_NAILS_);
	// but.nextthink = -1;
	Ent (but).set (&qfields::nextthink, -1.0f);
	// but.think = SUB_Null;
	Ent (but).set (&qfields::think, G->SUB_Null);
	// but.frame = 1;   // use alternate textures
	Ent (but).set (&qfields::frame, 1.0f);
	// but.velocity = '0 0 0';
	Ent (but).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// but.takedamage = DAMAGE_NO;
	Ent (but).set (&qfields::takedamage, 0.0f);
	// setorigin(but, but.pos2);
	QBUILTIN(qb::setorigin, but, E(but)->pos2);
	// };
}

// honey_buttons.qc:15
void button_enable (int but)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_enable, 13);
	// but.state = STATE_BOTTOM;
	Ent (but).set (&qfields::state, G->TRUE_);
	// but.nextthink = -1;
	Ent (but).set (&qfields::nextthink, -1.0f);
	// but.think = SUB_Null;
	Ent (but).set (&qfields::think, G->SUB_Null);
	// but.frame = 0;   // use normal textures
	Ent (but).set (&qfields::frame, 0.0f);
	// but.velocity = '0 0 0';
	Ent (but).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(but.max_health){
	if (E(but)->max_health != 0.0f)
	{
		// but.takedamage = DAMAGE_YES;
		Ent (but).set (&qfields::takedamage, G->TRUE_);
		// but.health = but.max_health;
		Ent (but).set (&qfields::health, E(but)->max_health);
	}
	// setorigin(but, but.pos1);
	QBUILTIN(qb::setorigin, but, E(but)->pos1);
	// };
}

// honey_buttons.qc:29
void trigger_buttonenabler_enable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_buttonenabler_enable, 4);
	const Ent self = game::self ();
	int butt;
	// if(self.spawnflags & START_DISABLED){
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - START_DISABLED;
		self.set (&qfields::spawnflags, self->spawnflags - G->VR_ATT_DAGGER_);
		// butt = find(world, targetname, self.target);
		butt = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
		// while(butt){
		for (;;)
		{
			frame.loop (1);
			if (!butt) break;
			// button_enable(butt);
			qc::button_enable(butt);
			// butt = find(butt, targetname, self.target);
			butt = QBUILTINI(qb::find, butt, fld::targetname, self->target.bits ());
		}
		// }
	}
	// }
}

// honey_buttons.qc:44
void trigger_buttonenabler_disable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_buttonenabler_disable, 4);
	const Ent self = game::self ();
	int butt;
	// if((self.spawnflags & START_DISABLED) == 0){
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) == 0.0f)
	{
		// self.spawnflags = self.spawnflags | START_DISABLED;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// butt = find(world, targetname, self.target);
		butt = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
		// while(butt){
		for (;;)
		{
			frame.loop (1);
			if (!butt) break;
			// button_disable(butt);
			qc::button_disable(butt);
			// butt = find(butt, targetname, self.target);
			butt = QBUILTINI(qb::find, butt, fld::targetname, self->target.bits ());
		}
		// }
	}
	// }
}

// honey_buttons.qc:60
void trigger_buttonenabler_toggle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_buttonenabler_toggle, 4);
	const Ent self = game::self ();
	// if(self.spawnflags & START_DISABLED){
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// trigger_buttonenabler_enable();
		qc::trigger_buttonenabler_enable();
		// }
		return;
	}
	// trigger_buttonenabler_disable();
	qc::trigger_buttonenabler_disable();
	// }
}

// honey_buttons.qc:69
void trigger_buttontoggle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_buttontoggle, 3);
	const Ent self = game::self ();
	// self.use = trigger_buttonenabler_toggle;
	self.set (&qfields::use, G->trigger_buttonenabler_toggle);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void button_disable ()
{
	float *const qg = qcvm->globals;
	qc::button_disable (I(OFS_PARM0));
	QCPP_DONEG();
}
void button_enable ()
{
	float *const qg = qcvm->globals;
	qc::button_enable (I(OFS_PARM0));
	QCPP_DONEG();
}
void trigger_buttonenabler_enable ()
{
	float *const qg = qcvm->globals;
	qc::trigger_buttonenabler_enable ();
	QCPP_DONEG();
}
void trigger_buttonenabler_disable ()
{
	float *const qg = qcvm->globals;
	qc::trigger_buttonenabler_disable ();
	QCPP_DONEG();
}
void trigger_buttonenabler_toggle ()
{
	float *const qg = qcvm->globals;
	qc::trigger_buttonenabler_toggle ();
	QCPP_DONEG();
}
void trigger_buttontoggle ()
{
	float *const qg = qcvm->globals;
	qc::trigger_buttontoggle ();
	QCPP_DONEG();
}
} // namespace qct
