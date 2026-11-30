// honey_misc.cpp -- the game code of QuakeC's honey_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cnt = 519;
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int state = 529;
constexpr int use = 43;
constexpr int noise = 101;
constexpr int volume = 540;
constexpr int delay = 512;
constexpr int think = 44;
} // namespace fld
namespace qb
{
constexpr int lightstyle = 31;
constexpr int fileexists = 301;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int precache_sound = 18;
constexpr int spawn = 13;
constexpr int setorigin = 3;
} // namespace qb
} // namespace

namespace qc
{

// honey_misc.qc:2
void light_fade_in ()
{
	QCPP_ENTERF(8337, 3);
	// if(self.cnt == 0)   lightstyle(self.style, "b");
	switch (qcpp_case(E(G->self)->cnt))
	{
	case 0:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55408, "b"));
		// else if(self.cnt == 1)   lightstyle(self.style, "c");
		break;
	case 1:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55409, "c"));
		// else if(self.cnt == 2)   lightstyle(self.style, "d");
		break;
	case 2:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55410, "d"));
		// else if(self.cnt == 3)   lightstyle(self.style, "e");
		break;
	case 3:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55411, "e"));
		// else if(self.cnt == 4)   lightstyle(self.style, "f");
		break;
	case 4:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55412, "f"));
		// else if(self.cnt == 5)   lightstyle(self.style, "g");
		break;
	case 5:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55413, "g"));
		// else if(self.cnt == 6)   lightstyle(self.style, "h");
		break;
	case 6:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55414, "h"));
		// else if(self.cnt == 7)   lightstyle(self.style, "i");
		break;
	case 7:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55415, "i"));
		// else if(self.cnt == 8)   lightstyle(self.style, "j");
		break;
	case 8:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55416, "j"));
		// else if(self.cnt == 9)   lightstyle(self.style, "k");
		break;
	case 9:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55417, "k"));
		// else if(self.cnt == 10)  lightstyle(self.style, "l");
		break;
	case 10:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55418, "l"));
		// else if(self.cnt == 11){ lightstyle(self.style, "m");
		break;
	case 11:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55419, "m"));
		// return;
		QCPP_LEAVE(); return;
		break;
	}
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 395909, E(G->self)->cnt + 1.0f);
	// self.nextthink = time + self.waitmin;
	QSETF(G->self, fld::nextthink, 395913, G->time + E(G->self)->waitmin);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc.qc:22
void light_fade_out ()
{
	QCPP_ENTERF(8338, 3);
	// if(self.cnt == 11)  lightstyle(self.style, "l");
	switch (qcpp_case(E(G->self)->cnt))
	{
	case 11:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55418, "l"));
		// else if(self.cnt == 10)  lightstyle(self.style, "k");
		break;
	case 10:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55417, "k"));
		// else if(self.cnt == 9)   lightstyle(self.style, "j");
		break;
	case 9:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55416, "j"));
		// else if(self.cnt == 8)   lightstyle(self.style, "i");
		break;
	case 8:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55415, "i"));
		// else if(self.cnt == 7)   lightstyle(self.style, "h");
		break;
	case 7:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55414, "h"));
		// else if(self.cnt == 6)   lightstyle(self.style, "g");
		break;
	case 6:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55413, "g"));
		// else if(self.cnt == 5)   lightstyle(self.style, "f");
		break;
	case 5:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55412, "f"));
		// else if(self.cnt == 4)   lightstyle(self.style, "e");
		break;
	case 4:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55411, "e"));
		// else if(self.cnt == 3)   lightstyle(self.style, "d");
		break;
	case 3:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55410, "d"));
		// else if(self.cnt == 2)   lightstyle(self.style, "c");
		break;
	case 2:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55409, "c"));
		// else if(self.cnt == 1)   lightstyle(self.style, "b");
		break;
	case 1:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55408, "b"));
		// else if(self.cnt == 0) { lightstyle(self.style, "a");
		break;
	case 0:
		QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55407, "a"));
		// return;
		QCPP_LEAVE(); return;
		break;
	}
	// self.cnt = self.cnt - 1;
	QSETF(G->self, fld::cnt, 396002, E(G->self)->cnt - 1.0f);
	// self.nextthink = time + self.waitmin;
	QSETF(G->self, fld::nextthink, 396006, G->time + E(G->self)->waitmin);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc.qc:42
void model_candle_think ()
{
	QCPP_ENTERF(8339, 7);
	// self.frame = self.frame + 1;
	QSETF(G->self, fld::frame, 396011, E(G->self)->frame + 1.0f);
	// if(self.frame > 3)
	if (E(G->self)->frame > 3.0f)
	{
		// self.frame = 0;
		QSETF(G->self, fld::frame, 396016, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 396019, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// honey_misc.qc:50
void model_candle ()
{
	QCPP_ENTERF(8340, 2);
	float t0;
	// if(!fileexists("progs/candle.mdl")) { remove(self); return; }
	t0 = QBUILTINF(qb::fileexists, QSTR(58131, "progs/candle.mdl"));
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/candle.mdl");
	QBUILTIN(qb::precache_model, QSTR(58131, "progs/candle.mdl"));
	// setmodel(self, "progs/candle.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(58131, "progs/candle.mdl"));
	// };
	QCPP_LEAVE(); return;
}

// honey_misc.qc:62
void air_bubbles_use ()
{
	QCPP_ENTERF(8341, 7);
	// self.state = 1 - self.state;
	QSETF(G->self, fld::state, 396037, 1.0f - E(G->self)->state);
	// if(self.state){ //switch them on
	if (E(G->self)->state != 0.0f)
	{
		// make_bubbles();
		qc::make_bubbles();
		// }
		QCPP_LEAVE(); return;
	}
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 396044, -1.0f);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc.qc:73
void wow_whoa_plopp ()
{
	QCPP_ENTERF(8342, 2);
	// precache_sound("honey/blaahd.wav");
	I(OFS_PARM0) = QSTR(62822, "honey/blaahd.wav");
	QCPP_BUILTIN(396048, 1, 18); // precache_sound
	// ambientsound(self.origin, "honey/blaahd.wav", 1, ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(62822, "honey/blaahd.wav");
	F(OFS_PARM2) = 1.0f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(396053, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(396054, 0, qct::SUB_Remove);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc.qc:90
void ambient_use ()
{
	QCPP_ENTERF(8343, 6);
	// sound(self, CHAN_VOICE, self.noise, self.volume, self.delay);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, E(G->self)->delay);
	// self.use = SUB_Null;
	QSETI(G->self, fld::use, 396062, G->SUB_Null);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc.qc:96
void ambient_machine ()
{
	QCPP_ENTERF(8344, 4);
	// self.noise = "honey/machine.wav";
	QSETI(G->self, fld::noise, 396065, QSTR(62823, "honey/machine.wav"));
	// if(!self.volume) self.volume = 0.7;
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 396069, 0.699999988f);
	}
	// if(!self.delay) self.delay = ATTN_NORM;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 396073, G->TRUE_);
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.use = ambient_use;
	QSETI(G->self, fld::use, 396077, G->ambient_use);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc.qc:105
void ambient_teleport ()
{
	QCPP_ENTERF(8345, 2);
	// precache_sound("ambience/hum1.wav");
	I(OFS_PARM0) = QSTR(56864, "ambience/hum1.wav");
	QCPP_BUILTIN(396081, 1, 18); // precache_sound
	// ambientsound(self.origin, "ambience/hum1.wav",0.5 , ATTN_STATIC);
	QSETV(OFS_PARM0, E(G->self)->origin);
	I(OFS_PARM1) = QSTR(56864, "ambience/hum1.wav");
	F(OFS_PARM2) = 0.5f;
	F(OFS_PARM3) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(396086, 4, 50); // ambientsound
	// SUB_Remove();
	QCPP_CALL(396087, 0, qct::SUB_Remove);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc.qc:113
void ambient_secret_think ()
{
	QCPP_ENTERF(8346, 1);
	float rnd, rnd2, t0;
	// rnd = random();
	rnd = qbi::random();
	// rnd2 = 0.5 + 0.5 * random();
	t0 = 0.5f * qbi::random();
	rnd2 = 0.5f + t0;
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions() != 0.0f;
	if (QI(t0))
	{
		// if(rnd < 0.25)
		if (rnd < 0.25f)
		{
			// sound(self, CHAN_AUTO, "honey/ting1.wav",rnd2 , 1.2);
			qc::sound(G->self, G->cVR_OffHand, QSTR(61169, "honey/ting1.wav"), rnd2, 1.20000005f);
			// else if(rnd < 0.5)
		}
		else if (rnd < 0.5f)
		{
			// sound(self, CHAN_AUTO, "honey/ting2.wav",rnd2 , 1.2);
			qc::sound(G->self, G->cVR_OffHand, QSTR(61170, "honey/ting2.wav"), rnd2, 1.20000005f);
			// else if(rnd < 0.75)
		}
		else if (rnd < 0.75f)
		{
			// sound(self, CHAN_AUTO, "honey/ting3.wav",rnd2 , 1.2);
			qc::sound(G->self, G->cVR_OffHand, QSTR(61171, "honey/ting3.wav"), rnd2, 1.20000005f);
			// else
			// sound(self, CHAN_AUTO, "honey/ting4.wav",rnd2 , 1.2);
		}
		else
		{
			qc::sound(G->self, G->cVR_OffHand, QSTR(61172, "honey/ting4.wav"), rnd2, 1.20000005f);
			// rnd = 0.2 + 3 * random();
		}
	}
	t0 = 3.0f * qbi::random();
	rnd = 0.200000003f + t0;
	// self.think = ambient_secret_think;
	QSETI(G->self, fld::think, 396133, G->ambient_secret_think);
	// self.nextthink = time + rnd;
	QSETF(G->self, fld::nextthink, 396136, G->time + rnd);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc.qc:146
int ambient_secret_spawn (glm::vec3 org)
{
	QCPP_ENTERF(8347, 1);
	int ambi, oself;
	// ambi = spawn();
	ambi = QBUILTINI(qb::spawn);
	// setorigin(ambi, org);
	QBUILTIN(qb::setorigin, ambi, org);
	// oself= self;
	oself = G->self;
	// self = ambi;
	G->self = ambi;
	// ambient_secret_think();
	qc::ambient_secret_think();
	// self = oself;
	G->self = oself;
	// return ambi;
	return QRET(ambi);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void light_fade_in ()
{
	float *const qg = qcvm->globals;
	qc::light_fade_in ();
	QCPP_DONEG();
}
void light_fade_out ()
{
	float *const qg = qcvm->globals;
	qc::light_fade_out ();
	QCPP_DONEG();
}
void model_candle_think ()
{
	float *const qg = qcvm->globals;
	qc::model_candle_think ();
	QCPP_DONEG();
}
void model_candle ()
{
	float *const qg = qcvm->globals;
	qc::model_candle ();
	QCPP_DONEG();
}
void air_bubbles_use ()
{
	float *const qg = qcvm->globals;
	qc::air_bubbles_use ();
	QCPP_DONEG();
}
void wow_whoa_plopp ()
{
	float *const qg = qcvm->globals;
	qc::wow_whoa_plopp ();
	QCPP_DONEG();
}
void ambient_use ()
{
	float *const qg = qcvm->globals;
	qc::ambient_use ();
	QCPP_DONEG();
}
void ambient_machine ()
{
	float *const qg = qcvm->globals;
	qc::ambient_machine ();
	QCPP_DONEG();
}
void ambient_teleport ()
{
	float *const qg = qcvm->globals;
	qc::ambient_teleport ();
	QCPP_DONEG();
}
void ambient_secret_think ()
{
	float *const qg = qcvm->globals;
	qc::ambient_secret_think ();
	QCPP_DONEG();
}
void ambient_secret_spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ambient_secret_spawn (QV(OFS_PARM0));
}
} // namespace qct
