// honey_buttons.cpp -- the game code of QuakeC's honey_buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_buttons.qc:4
void button_disable (Ent but)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_disable);
	// but.state = STATE_DISABLED;
	but.set (&qfields::state, qk::STATE_DISABLED);
	// but.nextthink = -1;
	but.set (&qfields::nextthink, -1.0f);
	// but.think = SUB_Null;
	but.set (&qfields::think, G->SUB_Null);
	// but.frame = 1;   // use alternate textures
	but.set (&qfields::frame, 1.0f);
	// but.velocity = '0 0 0';
	but.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// but.takedamage = DAMAGE_NO;
	but.set (&qfields::takedamage, 0.0f);
	// setorigin(but, but.pos2);
	bi::setorigin (but, E (but)->pos2);
	// };
}

// honey_buttons.qc:15
void button_enable (Ent but)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_enable);
	// but.state = STATE_BOTTOM;
	but.set (&qfields::state, qk::STATE_BOTTOM);
	// but.nextthink = -1;
	but.set (&qfields::nextthink, -1.0f);
	// but.think = SUB_Null;
	but.set (&qfields::think, G->SUB_Null);
	// but.frame = 0;   // use normal textures
	but.set (&qfields::frame, 0.0f);
	// but.velocity = '0 0 0';
	but.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(but.max_health){
	if (E (but)->max_health != 0.0f)
	{
		// but.takedamage = DAMAGE_YES;
		but.set (&qfields::takedamage, qk::DAMAGE_YES);
		// but.health = but.max_health;
		but.set (&qfields::health, E (but)->max_health);
	}
	// setorigin(but, but.pos1);
	bi::setorigin (but, E (but)->pos1);
	// };
}

// honey_buttons.qc:29
void trigger_buttonenabler_enable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_buttonenabler_enable);
	int butt;
	// if(self.spawnflags & START_DISABLED){
	if ((float)((int)self->spawnflags & (int)qk::START_DISABLED) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - START_DISABLED;
		self.set (&qfields::spawnflags, self->spawnflags - qk::START_DISABLED);
		// butt = find(world, targetname, self.target);
		butt = bi::find (G->world, fld::targetname, self->target).ofs ();
		// while(butt){
		for (;;)
		{
			frame.loop ();
			if (!butt)
				break;
			// button_enable(butt);
			qc::button_enable (Ent (butt));
			// butt = find(butt, targetname, self.target);
			butt = bi::find (Ent (butt), fld::targetname, self->target).ofs ();
		}
		// }
	}
	// }
}

// honey_buttons.qc:44
void trigger_buttonenabler_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_buttonenabler_disable);
	int butt;
	// if((self.spawnflags & START_DISABLED) == 0){
	if ((float)((int)self->spawnflags & (int)qk::START_DISABLED) == 0.0f)
	{
		// self.spawnflags = self.spawnflags | START_DISABLED;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::START_DISABLED));
		// butt = find(world, targetname, self.target);
		butt = bi::find (G->world, fld::targetname, self->target).ofs ();
		// while(butt){
		for (;;)
		{
			frame.loop ();
			if (!butt)
				break;
			// button_disable(butt);
			qc::button_disable (Ent (butt));
			// butt = find(butt, targetname, self.target);
			butt = bi::find (Ent (butt), fld::targetname, self->target).ofs ();
		}
		// }
	}
	// }
}

// honey_buttons.qc:60
void trigger_buttonenabler_toggle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_buttonenabler_toggle);
	// if(self.spawnflags & START_DISABLED){
	if ((float)((int)self->spawnflags & (int)qk::START_DISABLED) != 0.0f)
	{
		// trigger_buttonenabler_enable();
		qc::trigger_buttonenabler_enable (self);
		// }
		return;
	}
	// trigger_buttonenabler_disable();
	qc::trigger_buttonenabler_disable (self);
	// }
}

// honey_buttons.qc:69
void trigger_buttontoggle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_buttontoggle);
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
	float* const qg = qcvm->globals;
	qc::button_disable (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void button_enable ()
{
	float* const qg = qcvm->globals;
	qc::button_enable (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void trigger_buttonenabler_enable ()
{
	float* const qg = qcvm->globals;
	qc::trigger_buttonenabler_enable (game::self ());
	QCPP_DONEG ();
}
void trigger_buttonenabler_disable ()
{
	float* const qg = qcvm->globals;
	qc::trigger_buttonenabler_disable (game::self ());
	QCPP_DONEG ();
}
void trigger_buttonenabler_toggle ()
{
	float* const qg = qcvm->globals;
	qc::trigger_buttonenabler_toggle (game::self ());
	QCPP_DONEG ();
}
void trigger_buttontoggle ()
{
	float* const qg = qcvm->globals;
	qc::trigger_buttontoggle (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
