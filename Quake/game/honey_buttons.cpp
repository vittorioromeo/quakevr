// honey_buttons.cpp -- the game code of QuakeC's honey_buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int state = 529;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int velocity = 16;
constexpr int takedamage = 59;
constexpr int health = 48;
constexpr int spawnflags = 89;
constexpr int targetname = 91;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int find = 17;
} // namespace qb
} // namespace

namespace qc
{

// honey_buttons.qc:4
void button_disable (int but)
{
	QCPP_ENTERF(8296, 15);
	// but.state = STATE_DISABLED;
	QSETF(but, fld::state, 394713, G->AID_LAVA_NAILS_);
	// but.nextthink = -1;
	QSETF(but, fld::nextthink, 394715, -1.0f);
	// but.think = SUB_Null;
	QSETI(but, fld::think, 394717, G->SUB_Null);
	// but.frame = 1;   // use alternate textures
	QSETF(but, fld::frame, 394719, 1.0f);
	// but.velocity = '0 0 0';
	QSETV3(but, fld::velocity, 394721, glm::vec3(0.0f, 0.0f, 0.0f));
	// but.takedamage = DAMAGE_NO;
	QSETF(but, fld::takedamage, 394723, 0.0f);
	// setorigin(but, but.pos2);
	QBUILTIN(qb::setorigin, but, E(but)->pos2);
	// };
	QCPP_LEAVE(); return;
}

// honey_buttons.qc:15
void button_enable (int but)
{
	QCPP_ENTERF(8297, 13);
	// but.state = STATE_BOTTOM;
	QSETF(but, fld::state, 394729, G->TRUE_);
	// but.nextthink = -1;
	QSETF(but, fld::nextthink, 394731, -1.0f);
	// but.think = SUB_Null;
	QSETI(but, fld::think, 394733, G->SUB_Null);
	// but.frame = 0;   // use normal textures
	QSETF(but, fld::frame, 394735, 0.0f);
	// but.velocity = '0 0 0';
	QSETV3(but, fld::velocity, 394737, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(but.max_health){
	if (E(but)->max_health != 0.0f)
	{
		// but.takedamage = DAMAGE_YES;
		QSETF(but, fld::takedamage, 394742, G->TRUE_);
		// but.health = but.max_health;
		QSETF(but, fld::health, 394745, E(but)->max_health);
	}
	// setorigin(but, but.pos1);
	QBUILTIN(qb::setorigin, but, E(but)->pos1);
	// };
	QCPP_LEAVE(); return;
}

// honey_buttons.qc:29
void trigger_buttonenabler_enable ()
{
	QCPP_ENTERF(8298, 4);
	int butt;
	// if(self.spawnflags & START_DISABLED){
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - START_DISABLED;
		QSETF(G->self, fld::spawnflags, 394757, E(G->self)->spawnflags - G->VR_ATT_DAGGER_);
		// butt = find(world, targetname, self.target);
		butt = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// while(butt){
		for (;;)
		{
			QCPP_LOOP(1);
			if (!butt) break;
			// button_enable(butt);
			qc::button_enable(butt);
			// butt = find(butt, targetname, self.target);
			butt = QBUILTINI(qb::find, butt, fld::targetname, QF(E(G->self)->target));
		}
		// }
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_buttons.qc:44
void trigger_buttonenabler_disable ()
{
	QCPP_ENTERF(8299, 4);
	int butt;
	// if((self.spawnflags & START_DISABLED) == 0){
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) == 0.0f)
	{
		// self.spawnflags = self.spawnflags | START_DISABLED;
		QSETF(G->self, fld::spawnflags, 394780, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		// butt = find(world, targetname, self.target);
		butt = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// while(butt){
		for (;;)
		{
			QCPP_LOOP(1);
			if (!butt) break;
			// button_disable(butt);
			qc::button_disable(butt);
			// butt = find(butt, targetname, self.target);
			butt = QBUILTINI(qb::find, butt, fld::targetname, QF(E(G->self)->target));
		}
		// }
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_buttons.qc:60
void trigger_buttonenabler_toggle ()
{
	QCPP_ENTERF(8300, 4);
	// if(self.spawnflags & START_DISABLED){
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// trigger_buttonenabler_enable();
		qc::trigger_buttonenabler_enable();
		// }
		QCPP_LEAVE(); return;
	}
	// trigger_buttonenabler_disable();
	qc::trigger_buttonenabler_disable();
	// }
	QCPP_LEAVE(); return;
}

// honey_buttons.qc:69
void trigger_buttontoggle ()
{
	QCPP_ENTERF(8301, 3);
	// self.use = trigger_buttonenabler_toggle;
	QSETI(G->self, fld::use, 394805, G->trigger_buttonenabler_toggle);
	// }
	QCPP_LEAVE(); return;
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
