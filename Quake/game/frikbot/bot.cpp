// bot.cpp -- the game code of QuakeC's frikbot/bot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "gview/frikbot/bot.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int bot_map_load = 9435;
constexpr int stuffcmd = 9452;
constexpr int setspawnparms = 9453;
constexpr int sprint = 9454;
constexpr int centerprint = 9455;
constexpr int aim = 9456;
constexpr int bot_heard = 9457;
constexpr int sound = 9458;
constexpr int sound_pitch = 9459;
constexpr int WriteByte = 9460;
constexpr int WriteChar = 9461;
constexpr int WriteShort = 9462;
constexpr int WriteLong = 9463;
constexpr int WriteCoord = 9464;
constexpr int WriteAngle = 9465;
constexpr int WriteString = 9466;
constexpr int WriteEntity = 9467;
constexpr int botcam = 9468;
constexpr int botcam_u = 9469;
constexpr int ClientFixRankings = 9470;
constexpr int ClientInRankings = 9471;
constexpr int ClientDisconnected = 9472;
constexpr int BotPreFrame = 9473;
constexpr int BotPostFrame = 9474;
constexpr int BotSay = 9475;
constexpr int BotSayInit = 9476;
constexpr int BotSay2 = 9477;
constexpr int BotSayTeam = 9478;
constexpr int BotInit = 9479;
constexpr int UpdateClient = 9480;
constexpr int ClientBitFlag = 9481;
constexpr int ClientNextAvailable = 9482;
constexpr int DeveloperLightning = 9483;
constexpr int FindAnotherColor = 9484;
constexpr int GetClientEntity = 9485;
constexpr int BotConnect = 9486;
constexpr int BotDisconnect = 9487;
constexpr int BotInvalidClientNo = 9488;
constexpr int LoadWaypoint = 9489;
constexpr int bot_return = 9490;
constexpr int WaypointWatch = 9491;
constexpr int BotFrame = 9492;
constexpr int BotImpulses = 9493;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm botcam {63997}; // "botcam"
constexpr game::StrImm dm1 {63991}; // "dm1"
constexpr game::StrImm dm2 {63992}; // "dm2"
constexpr game::StrImm dm3 {63993}; // "dm3"
constexpr game::StrImm dm4 {63994}; // "dm4"
constexpr game::StrImm dm5 {63995}; // "dm5"
constexpr game::StrImm dm6 {63996}; // "dm6"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm exec_maps {64004}; // "exec maps/"
constexpr game::StrImm items_inv3_wav {54013}; // "items/inv3.wav"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm no_one_left_to_track_nl {63998}; // "No one left to track!\n"
constexpr game::StrImm now_tracking {63999}; // "Now tracking "
constexpr game::StrImm phys_obj {64000}; // "phys_obj"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_s_bubble_spr {56742}; // "progs/s_bubble.spr"
constexpr game::StrImm progs_s_light_spr {56718}; // "progs/s_light.spr"
constexpr game::StrImm saved1 {51099}; // "saved1"
constexpr game::StrImm saved4 {51102}; // "saved4"
constexpr game::StrImm scratch1 {51103}; // "scratch1"
constexpr game::StrImm scratch2 {51104}; // "scratch2"
constexpr game::StrImm scratch3 {51105}; // "scratch3"
constexpr game::StrImm unable_to_connect_a_bot_server {64001}; // "Unable to connect a bot, server is full.\n"
constexpr game::StrImm way_nl {64005}; // ".way\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// frikbot/bot.qc:106
void bot_map_load ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_map_load);
	// if(mapname == "dm1")
	if (QCPP_SEQ (G->mapname, qstr::dm1))
	{
		// map_dm1();
		qc::map_dm1 ();
		// };
		return;
	}
	// else if(mapname == "dm2")
	if (QCPP_SEQ (G->mapname, qstr::dm2))
	{
		// map_dm2();
		qc::map_dm2 ();
		// };
		return;
	}
	// else if(mapname == "dm3")
	if (QCPP_SEQ (G->mapname, qstr::dm3))
	{
		// map_dm3();
		qc::map_dm3 ();
		// };
		return;
	}
	// else if(mapname == "dm4")
	if (QCPP_SEQ (G->mapname, qstr::dm4))
	{
		// map_dm4();
		qc::map_dm4 ();
		// };
		return;
	}
	// else if(mapname == "dm5")
	if (QCPP_SEQ (G->mapname, qstr::dm5))
	{
		// map_dm5();
		qc::map_dm5 ();
		// };
		return;
	}
	// else if(mapname == "dm6")
	if (QCPP_SEQ (G->mapname, qstr::dm6))
	{
		// map_dm6();
		qc::map_dm6 ();
	}
	// };
}

// frikbot/bot.qc:344
void stuffcmd (Ent client, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stuffcmd);
	// if(client.ishuman == 1)
	if (E (client)->ishuman == 1.0f)
	{
		// frik_stuffcmd(client, s);
		bi::frik_stuffcmd (client, s.id ());
	}
	// b_temp1 = player_head;
	G->b_temp1 = G->player_head;
	// while(b_temp1)
	for (;;)
	{
		frame.loop ();
		if (!G->b_temp1)
			break;
		// if(b_temp1.classname == "botcam")
		if (QCPP_SEQ (E (G->b_temp1)->classname, qstr::botcam))
		{
			// if((b_temp1.enemy == client) && b_temp1.ishuman)
			if ((E (G->b_temp1)->enemy == client) && E (G->b_temp1)->ishuman)
			{
				// frik_stuffcmd(b_temp1, s);
				bi::frik_stuffcmd (G->b_temp1, s.id ());
			}
			// b_temp1 = b_temp1._next;
		}
		G->b_temp1 = E (G->b_temp1)->_next;
	}
	// }
	// };
}

// frikbot/bot.qc:361
void setspawnparms (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setspawnparms);
	// if(e.ishuman == 1)
	if (E (e)->ishuman == 1.0f)
	{
		// frik_setspawnparms(e);
		bi::frik_setspawnparms (e);
		// };
		return;
	}
	// b_temp1 = player_head;
	G->b_temp1 = G->player_head;
	// while(b_temp1)
	for (;;)
	{
		frame.loop ();
		if (!G->b_temp1)
			break;
		// if(b_temp1.ishuman)
		if (E (G->b_temp1)->ishuman != 0.0f)
		{
			// frik_setspawnparms(b_temp1);
			bi::frik_setspawnparms (G->b_temp1);
			// return;
			return;
		}
		// b_temp1 = b_temp1._next;
		G->b_temp1 = E (G->b_temp1)->_next;
	}
	// }
	// SetNewParms();
	qc::SetNewParms ();
	// };
}

// frikbot/bot.qc:380
void sprint (Ent client, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sprint);
	// if(client.ishuman == 1)
	if (E (client)->ishuman == 1.0f)
	{
		// frik_sprint(client, s);
		bi::frik_sprint (client, s.id ());
	}
	// b_temp1 = player_head;
	G->b_temp1 = G->player_head;
	// while(b_temp1)
	for (;;)
	{
		frame.loop ();
		if (!G->b_temp1)
			break;
		// if(b_temp1.classname == "botcam")
		if (QCPP_SEQ (E (G->b_temp1)->classname, qstr::botcam))
		{
			// if((b_temp1.enemy == client) && b_temp1.ishuman)
			if ((E (G->b_temp1)->enemy == client) && E (G->b_temp1)->ishuman)
			{
				// frik_sprint(b_temp1, s);
				bi::frik_sprint (G->b_temp1, s.id ());
			}
			// b_temp1 = b_temp1._next;
		}
		G->b_temp1 = E (G->b_temp1)->_next;
	}
	// }
	// };
}

// frikbot/bot.qc:397
void centerprint (Ent client, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::centerprint);
	// if(client.ishuman == 1)
	if (E (client)->ishuman == 1.0f)
	{
		// frik_centerprint(client, s);
		bi::frik_centerprint (client, s.id ());
	}
	// b_temp1 = player_head;
	G->b_temp1 = G->player_head;
	// while(b_temp1)
	for (;;)
	{
		frame.loop ();
		if (!G->b_temp1)
			break;
		// if(b_temp1.classname == "botcam")
		if (QCPP_SEQ (E (G->b_temp1)->classname, qstr::botcam))
		{
			// if((b_temp1.enemy == client) && b_temp1.ishuman)
			if ((E (G->b_temp1)->enemy == client) && E (G->b_temp1)->ishuman)
			{
				// frik_centerprint(b_temp1, s);
				bi::frik_centerprint (G->b_temp1, s.id ());
			}
			// b_temp1 = b_temp1._next;
		}
		G->b_temp1 = E (G->b_temp1)->_next;
	}
	// }
	// };
}

// frikbot/bot.qc:414
glm::vec3 aim (Ent e, float sped)
{
	QCPP_VM ();
	const FnFrame frame (fnum::aim);
	// e.missile_speed = sped;
	e.set (&qfields::missile_speed, sped);
	// return frik_aim(e, sped);
	return bi::frik_aim (e.ofs (), sped);
}

// frikbot/bot.qc:421
void bot_heard (Ent e, Str samp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_heard);
	// if(samp == "items/inv3.wav")
	if (QCPP_SEQ (samp, qstr::items_inv3_wav))
	{
		// return;
		return;
	}
	// else if(e.classname == "player")
	if (QCPP_SEQ (E (e)->classname, qstr::player))
	{
		// e.b_sound = time + 1;
		e.set (&qfields::b_sound, G->time + 1.0f);
		// };
		return;
	}
	// else if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// other.b_sound = time + 1;
		G->other.set (&qfields::b_sound, G->time + 1.0f);
	}
	// };
}

// frikbot/bot.qc:431
void sound (Ent e, float chan, Str samp, float vol, float atten)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sound);
	// frik_sound(e, chan, samp, vol, atten);
	bi::frik_sound (e.ofs (), chan, samp.id (), vol, atten);
	// bot_heard(e, samp);
	qc::bot_heard (e, samp);
	// };
}

// frikbot/bot.qc:439
void sound_pitch (Ent e, float chan, Str samp, float vol, float atten, float xPitch)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sound_pitch);
	// frik_sound_pitch(e, chan, samp, vol, atten, xPitch);
	bi::frik_sound_pitch (e.ofs (), chan, samp.id (), vol, atten, xPitch);
	// bot_heard(e, samp);
	qc::bot_heard (e, samp);
	// };
}

// frikbot/bot.qc:444
void WriteByte (float to, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WriteByte);
	// if((to == MSG_ONE) && (msg_entity.ishuman != TRUE))
	if (to == G->TRUE_ && E (G->msg_entity)->ishuman != G->TRUE_)
	{
		// return;
		return;
	}
	// frik_WriteByte(to, f);
	bi::frik_WriteByte (to, f);
	// };
}

// frikbot/bot.qc:450
void WriteChar (float to, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WriteChar);
	// if((to == MSG_ONE) && (msg_entity.ishuman != TRUE))
	if (to == G->TRUE_ && E (G->msg_entity)->ishuman != G->TRUE_)
	{
		// return;
		return;
	}
	// frik_WriteChar(to, f);
	bi::frik_WriteChar (to, f);
	// };
}

// frikbot/bot.qc:456
void WriteShort (float to, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WriteShort);
	// if((to == MSG_ONE) && (msg_entity.ishuman != TRUE))
	if (to == G->TRUE_ && E (G->msg_entity)->ishuman != G->TRUE_)
	{
		// return;
		return;
	}
	// frik_WriteShort(to, f);
	bi::frik_WriteShort (to, f);
	// };
}

// frikbot/bot.qc:462
void WriteLong (float to, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WriteLong);
	// if((to == MSG_ONE) && (msg_entity.ishuman != TRUE))
	if (to == G->TRUE_ && E (G->msg_entity)->ishuman != G->TRUE_)
	{
		// return;
		return;
	}
	// frik_WriteLong(to, f);
	bi::frik_WriteLong (to, f);
	// };
}

// frikbot/bot.qc:468
void WriteCoord (float to, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WriteCoord);
	// if((to == MSG_ONE) && (msg_entity.ishuman != TRUE))
	if (to == G->TRUE_ && E (G->msg_entity)->ishuman != G->TRUE_)
	{
		// return;
		return;
	}
	// frik_WriteCoord(to, f);
	bi::frik_WriteCoord (to, f);
	// };
}

// frikbot/bot.qc:474
void WriteAngle (float to, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WriteAngle);
	// if((to == MSG_ONE) && (msg_entity.ishuman != TRUE))
	if (to == G->TRUE_ && E (G->msg_entity)->ishuman != G->TRUE_)
	{
		// return;
		return;
	}
	// frik_WriteAngle(to, f);
	bi::frik_WriteAngle (to, f);
	// };
}

// frikbot/bot.qc:480
void WriteString (float to, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WriteString);
	// if((to == MSG_ONE) && (msg_entity.ishuman != TRUE))
	if (to == G->TRUE_ && E (G->msg_entity)->ishuman != G->TRUE_)
	{
		// return;
		return;
	}
	// frik_WriteString(to, s);
	bi::frik_WriteString (to, s.id ());
	// };
}

// frikbot/bot.qc:486
void WriteEntity (float to, Ent s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WriteEntity);
	// if((to == MSG_ONE) && (msg_entity.ishuman != TRUE))
	if (to == G->TRUE_ && E (G->msg_entity)->ishuman != G->TRUE_)
	{
		// return;
		return;
	}
	// frik_WriteEntity(to, s);
	bi::frik_WriteEntity (to, s.ofs ());
	// };
}

// frikbot/bot.qc:500
float botcam (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::botcam);
	glm::vec3 v0;
	// if(self.classname != "botcam")
	if (QI (QCPP_SNE (self->classname, qstr::botcam)))
	{
		// return FALSE;
		return 0.0f;
	}
	// setorigin(self, self.enemy.origin);
	bi::setorigin (self, E (self->enemy)->origin);
	// self.items = self.enemy.items;
	self.set (&qfields::items, E (self->enemy)->items);
	// self.weapon = self.enemy.weapon;
	self.set (&qfields::weapon, E (self->enemy)->weapon);
	// self.weaponmodel = self.enemy.weaponmodel;
	self.set (&qfields::weaponmodel, E (self->enemy)->weaponmodel);
	// self.currentammo = self.enemy.currentammo;
	self.set (&qfields::currentammo, E (self->enemy)->currentammo);
	// self.weaponframe = self.enemy.weaponframe;
	self.set (&qfields::weaponframe, E (self->enemy)->weaponframe);
	// self.ammo_shells = self.enemy.ammo_shells;
	self.set (&qfields::ammo_shells, E (self->enemy)->ammo_shells);
	// self.ammo_nails = self.enemy.ammo_nails;
	self.set (&qfields::ammo_nails, E (self->enemy)->ammo_nails);
	// self.ammo_rockets= self.enemy.ammo_rockets;
	self.set (&qfields::ammo_rockets, E (self->enemy)->ammo_rockets);
	// self.ammo_cells = self.enemy.ammo_cells;
	self.set (&qfields::ammo_cells, E (self->enemy)->ammo_cells);
	// self.view_ofs = self.enemy.view_ofs;
	v0 = E (self->enemy)->view_ofs;
	self.set (&qfields::view_ofs, v0);
	// self.health = self.enemy.health;
	self.set (&qfields::health, E (self->enemy)->health);
	// self.armorvalue = self.enemy.armorvalue;
	self.set (&qfields::armorvalue, E (self->enemy)->armorvalue);
	// self.dmg_take = self.enemy.dmg_take;
	self.set (&qfields::dmg_take, E (self->enemy)->dmg_take);
	// self.dmg_save = self.enemy.dmg_save;
	self.set (&qfields::dmg_save, E (self->enemy)->dmg_save);
	// self.dmg_inflictor = self.enemy.dmg_inflictor;
	self.set (&qfields::dmg_inflictor, E (self->enemy)->dmg_inflictor);
	// self.punchangle = self.enemy.punchangle;
	v0 = E (self->enemy)->punchangle;
	self.set (&qfields::punchangle, v0);
	// self.deadflag = self.enemy.deadflag;
	self.set (&qfields::deadflag, E (self->enemy)->deadflag);
	// msg_entity = self;
	G->msg_entity = self;
	// WriteByte(MSG_ONE,5);
	qc::WriteByte (G->TRUE_, 5.0f);
	// WriteEntity (MSG_ONE, self.enemy);
	qc::WriteEntity (G->TRUE_, self->enemy);
	// WriteByte(MSG_ONE, 10);
	qc::WriteByte (G->TRUE_, 10.0f);
	// WriteAngle (MSG_ONE,self.enemy.v_angle_x);
	qc::WriteAngle (G->TRUE_, E (self->enemy)->v_angle.x);
	// WriteAngle (MSG_ONE,self.enemy.v_angle_y);
	qc::WriteAngle (G->TRUE_, E (self->enemy)->v_angle.y);
	// WriteAngle (MSG_ONE,self.enemy.v_angle_z);
	qc::WriteAngle (G->TRUE_, E (self->enemy)->v_angle.z);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// return TRUE;
	return G->TRUE_;
}

// frikbot/bot.qc:535
void botcam_u ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::botcam_u);
	// if(self.classname != "botcam")
	if (QI (QCPP_SNE (E (G->self)->classname, qstr::botcam)))
	{
		// self.enemy = player_head;
		game::self ().set (&qfields::enemy, G->player_head);
		// else
	}
	else
	{
		// self.enemy = self.enemy._next;
		do
		{
			frame.loop ();
			game::self ().set (&qfields::enemy, E (E (G->self)->enemy)->_next);
			// while (self.enemy.classname == "botcam");
		} while (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::botcam));
		// if(self.enemy == self)
	}
	if (E (G->self)->enemy == G->self)
	{
		// self.enemy = self.enemy._next;
		do
		{
			frame.loop ();
			game::self ().set (&qfields::enemy, E (E (G->self)->enemy)->_next);
			// while (self.enemy.classname == "botcam");
		} while (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::botcam));
	}
	// self.classname = "botcam";
	game::self ().set (&qfields::classname, qstr::botcam);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.takedamage = DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// sprint(self, "No one left to track!\n");
		qc::sprint (G->self, qstr::no_one_left_to_track_nl);
		// msg_entity = self;
		G->msg_entity = G->self;
		// WriteByte(MSG_ONE,5);
		qc::WriteByte (G->TRUE_, 5.0f);
		// WriteEntity (MSG_ONE, self);
		qc::WriteEntity (G->TRUE_, G->self);
		// PutClientInServer();
		qc::PutClientInServer ();
		// return;
		return;
	}
	// if(!self.enemy.ishuman)
	if (!QI (E (E (G->self)->enemy)->ishuman))
	{
		// self.enemy.dmg_take = 0;
		Ent (E (G->self)->enemy).set (&qfields::dmg_take, 0.0f);
		// self.enemy.dmg_save = 0;
		Ent (E (G->self)->enemy).set (&qfields::dmg_save, 0.0f);
	}
	// sprint(self, "Now tracking ");
	qc::sprint (G->self, qstr::now_tracking);
	// sprint(self, self.enemy.netname);
	qc::sprint (G->self, Str (QI (E (E (G->self)->enemy)->netname.bits ())));
	// sprint(self, "\n");
	qc::sprint (G->self, qstr::nl);
	// };
}

// frikbot/bot.qc:589
void ClientFixRankings (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientFixRankings);
	float t1 = F (86398); // (read before written on a path: the VM's slot)
	float cno, t0;
	// if(self.switch_wallhug > time)
	if (self->switch_wallhug > G->time)
	{
		// return;
		return;
	}
	// self.switch_wallhug = 0;
	self.set (&qfields::switch_wallhug, 0.0f);
	// b_temp2 = nextent(world);
	G->b_temp2 = Ent (bi::nextent (G->world).ofs ());
	// cno = 0;
	cno = 0.0f;
	// while (cno < max_clients)
	for (;;)
	{
		frame.loop ();
		if (!(cno < G->max_clients))
			break;
		// if((!b_temp2.ishuman) && (active_clients & ClientBitFlag(cno)))
		t0 = !E (G->b_temp2)->ishuman;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::ClientBitFlag (cno);
			t1 = (float)((int)G->active_clients & (int)F (OFS_RETURN));
		}
		if (t0 && t1)
		{
			// UpdateClient(b_temp2);
			qc::UpdateClient (G->b_temp2);
		}
		// cno = cno + 1;
		cno = cno + 1.0f;
		// b_temp2 = nextent(b_temp2);
		G->b_temp2 = Ent (bi::nextent (G->b_temp2).ofs ());
	}
	// }
	// };
}

// frikbot/bot.qc:609
void ClientInRankings ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientInRankings);
	const Ent self = game::self ();
	float cno, t0;
	int t1 = I (86398); // (read before written on a path: the VM's slot)
	// cno = self.colormap - 1;
	cno = self->colormap - 1.0f;
	// BotInvalidClientNo (cno);
	qc::BotInvalidClientNo (cno);
	// if(player_head)
	if (G->player_head)
	{
		// player_head._last = self;
		G->player_head.set (&qfields::_last, G->self);
	}
	// self._next = player_head;
	self.set (&qfields::_next, G->player_head);
	// self._last = world;
	self.set (&qfields::_last, G->world);
	// player_head = self;
	G->player_head = G->self;
	// if(!self.phys_obj)
	if (!self->phys_obj)
	{
		// b_temp2 = phys_head;
		G->b_temp2 = G->phys_head;
		// while (b_temp2 != world && b_temp2.owner != self)
		for (;;)
		{
			frame.loop ();
			t0 = G->b_temp2 != G->world;
			if (QI (t0))
			{
				t1 = QI (E (G->b_temp2)->owner != G->self);
			}
			if (!(t0 && QF (t1)))
				break;
			// b_temp2 = b_temp2._next;
			G->b_temp2 = E (G->b_temp2)->_next;
		}
		// self.phys_obj = b_temp2;
		self.set (&qfields::phys_obj, G->b_temp2);
	}
	// if(self.ishuman == 2)
	if (self->ishuman == 2.0f)
	{
		// self.ishuman = FALSE;
		self.set (&qfields::ishuman, 0.0f);
		// return;
		return;
	}
	// active_clients = active_clients | ClientBitFlag(cno);
	F (OFS_RETURN) = qc::ClientBitFlag (cno);
	G->active_clients = (float)((int)G->active_clients | (int)F (OFS_RETURN));
	// self.b_clientno = cno;
	self.set (&qfields::b_clientno, cno);
	// self.ishuman = TRUE;
	self.set (&qfields::ishuman, G->TRUE_);
	// self.switch_wallhug = time + 1;
	self.set (&qfields::switch_wallhug, G->time + 1.0f);
	// };
}

// frikbot/bot.qc:644
void ClientDisconnected (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientDisconnected);
	// if(player_head == self)
	if (G->player_head == self)
	{
		// player_head = self._next;
		G->player_head = self->_next;
	}
	// if(self._next)
	if (self->_next)
	{
		// self._next._last = self._last;
		self->_next.set (&qfields::_last, self->_last);
	}
	// if(self._last)
	if (self->_last)
	{
		// self._last._next = self._next;
		self->_last.set (&qfields::_next, self->_next);
	}
	// active_clients = active_clients - (active_clients & ClientBitFlag(self.b_clientno));
	F (OFS_RETURN) = qc::ClientBitFlag (self->b_clientno);
	G->active_clients = G->active_clients - (float)((int)G->active_clients & (int)F (OFS_RETURN));
	// };
}

// frikbot/bot.qc:663
float BotPreFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotPreFrame);
	// if(self.b_clientno == -1)
	if (self->b_clientno == -1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.ishuman)
	if (self->ishuman != 0.0f)
	{
		// if(self.switch_wallhug)
		if (self->switch_wallhug != 0.0f)
		{
			// ClientFixRankings();
			qc::ClientFixRankings (self);
		}
		// if(self.classname == "botcam")
		if (QCPP_SEQ (self->classname, qstr::botcam))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// if(self.b_frags != self.frags)
	}
	if (self->b_frags != self->frags)
	{
		// if(self.b_frags > self.frags)
		if (self->b_frags > self->frags)
		{
			// if(pointcontents(self.origin) == CONTENT_LAVA)
			if (bi::pointcontents (self->origin) == G->CONTENT_LAVA_)
			{
				// bot_start_topic(10);
				qc::bot_start_topic (self, 10.0f);
				// else
				// bot_start_topic(9);
			}
			else
			{
				qc::bot_start_topic (self, 9.0f);
				// else
				// bot_start_topic(2);
			}
		}
		else
		{
			qc::bot_start_topic (self, 2.0f);
			// self.b_frags = self.frags;
		}
		self.set (&qfields::b_frags, self->frags);
	}
	// DynamicWaypoint();
	qc::DynamicWaypoint (self);
	// return FALSE;
	return 0.0f;
}

// frikbot/bot.qc:693
float BotPostFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotPostFrame);
	float t0;
	// if(self.b_clientno == -1)
	if (E (G->self)->b_clientno == -1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.ishuman)
	if (E (G->self)->ishuman != 0.0f)
	{
		// if(waypoint_mode > WM_LOADED)
		if (G->waypoint_mode > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// bot_menu_display();
			qc::bot_menu_display ();
		}
		// BotImpulses();
		qc::BotImpulses ();
		// if(botcam())
		t0 = qc::botcam (game::self ()) != 0.0f;
		if (QI (t0))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// bot_setvrfields();
	}
	qc::bot_setvrfields ();
	// return FALSE;
	return 0.0f;
}

// frikbot/bot.qc:722
void BotSay (Ent self, Str h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotSay);
	// WriteByte(MSG_ALL, 8);
	qc::WriteByte (G->VR_ATT_DAGGER_, 8.0f);
	// WriteByte(MSG_ALL, 1);
	qc::WriteByte (G->VR_ATT_DAGGER_, 1.0f);
	// WriteString(MSG_ALL, self.netname);
	qc::WriteString (G->VR_ATT_DAGGER_, self->netname);
	// WriteByte(MSG_ALL, 8);
	qc::WriteByte (G->VR_ATT_DAGGER_, 8.0f);
	// WriteByte(MSG_ALL, 2);
	qc::WriteByte (G->VR_ATT_DAGGER_, 2.0f);
	// WriteString(MSG_ALL, h);
	qc::WriteString (G->VR_ATT_DAGGER_, h);
	// };
}

// frikbot/bot.qc:731
void BotSayInit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotSayInit);
	// WriteByte(MSG_ALL, 8);
	qc::WriteByte (G->VR_ATT_DAGGER_, 8.0f);
	// WriteByte(MSG_ALL, 1);
	qc::WriteByte (G->VR_ATT_DAGGER_, 1.0f);
	// WriteString(MSG_ALL, self.netname);
	F (OFS_PARM1) = self->netname.bits ();
	F (OFS_PARM0) = G->VR_ATT_DAGGER_;
	QCPP_CALL (428369, 2, qct::WriteString);
	// };
}

// frikbot/bot.qc:737
void BotSay2 (Str h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotSay2);
	// WriteByte(MSG_ALL, 8);
	qc::WriteByte (G->VR_ATT_DAGGER_, 8.0f);
	// WriteByte(MSG_ALL, 2);
	qc::WriteByte (G->VR_ATT_DAGGER_, 2.0f);
	// WriteString(MSG_ALL, h);
	qc::WriteString (G->VR_ATT_DAGGER_, h);
	// };
}

// frikbot/bot.qc:743
void BotSayTeam (Ent self, Str h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotSayTeam);
	int t;
	// if(!teamplay)
	if (!QI (G->teamplay))
	{
		// return;
		return;
	}
	// t = player_head;
	t = G->player_head.ofs ();
	// while(t)
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.team == self.team)
		if (E (t)->team == self->team)
		{
			// msg_entity = t;
			G->msg_entity = Ent (t);
			// WriteByte(MSG_ONE, 8);
			qc::WriteByte (G->TRUE_, 8.0f);
			// WriteByte(MSG_ONE, 1);
			qc::WriteByte (G->TRUE_, 1.0f);
			// WriteByte(MSG_ONE, 40);
			qc::WriteByte (G->TRUE_, 40.0f);
			// WriteString(MSG_ONE, self.netname);
			qc::WriteString (G->TRUE_, self->netname);
			// WriteByte(MSG_ONE, 8);
			qc::WriteByte (G->TRUE_, 8.0f);
			// WriteByte(MSG_ONE, 2);
			qc::WriteByte (G->TRUE_, 2.0f);
			// WriteByte(MSG_ONE, 41);
			qc::WriteByte (G->TRUE_, 41.0f);
			// WriteString(MSG_ONE, h);
			qc::WriteString (G->TRUE_, h);
		}
		// t = t._next;
		t = E (t)->_next.ofs ();
	}
	// }
	// };
}

// frikbot/bot.qc:775
void BotInit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotInit);
	float numents;
	int ent, fisent;
	// entity ent = nextent(world);
	ent = bi::nextent (G->world).ofs ();
	// max_clients = 0;
	G->max_clients = 0.0f;
	// while(ent != world)
	for (;;)
	{
		frame.loop ();
		if (!(ent != G->world.ofs ()))
			break;
		// max_clients = max_clients + 1;
		G->max_clients = G->max_clients + 1.0f;
		// ent = nextent(ent);
		ent = bi::nextent (Ent (ent)).ofs ();
	}
	// }
	// if(max_clients > 16)
	if (G->max_clients > 16.0f)
	{
		// max_clients = 16;
		G->max_clients = 16.0f;
	}
	// ent = nextent(world);
	ent = bi::nextent (G->world).ofs ();
	// entity fisent = world;
	fisent = G->world.ofs ();
	// float numents = 0;
	numents = 0.0f;
	// while (numents < max_clients)
	for (;;)
	{
		frame.loop ();
		if (!(numents < G->max_clients))
			break;
		// phys_head = spawn();
		G->phys_head = Ent (bi::spawn ().ofs ());
		// if(fisent)
		if (fisent)
		{
			// fisent._next = phys_head;
			Ent (fisent).set (&qfields::_next, G->phys_head);
		}
		// phys_head._last = fisent;
		G->phys_head.set (&qfields::_last, Ent (fisent));
		// fisent = phys_head;
		fisent = G->phys_head.ofs ();
		// ent.phys_obj = phys_head;
		Ent (ent).set (&qfields::phys_obj, G->phys_head);
		// phys_head.classname = "phys_obj";
		G->phys_head.set (&qfields::classname, qstr::phys_obj);
		// phys_head.owner = ent;
		G->phys_head.set (&qfields::owner, Ent (ent));
		// numents = numents + 1;
		numents = numents + 1.0f;
		// ent = nextent(ent);
		ent = bi::nextent (Ent (ent)).ofs ();
	}
	// }
	// precache_model("progs/s_light.spr");
	bi::precache_model (qstr::progs_s_light_spr);
	// precache_model("progs/s_bubble.spr");
	bi::precache_model (qstr::progs_s_bubble_spr);
	// };
}

// frikbot/bot.qc:834
void UpdateClient (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UpdateClient);
	// WriteByte(MSG_ALL, SVC_UPDATENAME);
	qc::WriteByte (G->VR_ATT_DAGGER_, G->IID_HORN_OF_CONJURING_);
	// WriteByte(MSG_ALL, who.b_clientno);
	qc::WriteByte (G->VR_ATT_DAGGER_, E (who)->b_clientno);
	// WriteString (MSG_ALL, who.netname);
	qc::WriteString (G->VR_ATT_DAGGER_, E (who)->netname);
	// WriteByte(MSG_ALL, SVC_UPDATECOLORS);
	qc::WriteByte (G->VR_ATT_DAGGER_, G->QVR_PARTICLE_PRESET_CONTACTSPARKS_);
	// WriteByte(MSG_ALL, who.b_clientno);
	qc::WriteByte (G->VR_ATT_DAGGER_, E (who)->b_clientno);
	// WriteByte(MSG_ALL, who.b_shirt * 16 + who.b_pants);
	qc::WriteByte (G->VR_ATT_DAGGER_, (E (who)->b_shirt * 16.0f) + E (who)->b_pants);
	// WriteByte(MSG_ALL, SVC_UPDATEFRAGS);
	qc::WriteByte (G->VR_ATT_DAGGER_, G->VR_GRAB_GRENADE_POUCH_);
	// WriteByte(MSG_ALL, who.b_clientno);
	qc::WriteByte (G->VR_ATT_DAGGER_, E (who)->b_clientno);
	// WriteShort (MSG_ALL, who.frags);
	qc::WriteShort (G->VR_ATT_DAGGER_, E (who)->frags);
	// };
}

// frikbot/bot.qc:847
float ClientBitFlag (float clientno)
{
	const FnFrame frame (fnum::ClientBitFlag);
	// if(clientno == 0)
	if (clientno == 0.0f)
	{
		// return 1;
		return 1.0f;
	}
	// else if(clientno == 1)
	if (clientno == 1.0f)
	{
		// return 2;
		return 2.0f;
	}
	// else if(clientno == 2)
	if (clientno == 2.0f)
	{
		// return 4;
		return 4.0f;
	}
	// else if(clientno == 3)
	if (clientno == 3.0f)
	{
		// return 8;
		return 8.0f;
	}
	// else if(clientno == 4)
	if (clientno == 4.0f)
	{
		// return 16;
		return 16.0f;
	}
	// else if(clientno == 5)
	if (clientno == 5.0f)
	{
		// return 32;
		return 32.0f;
	}
	// else if(clientno == 6)
	if (clientno == 6.0f)
	{
		// return 64;
		return 64.0f;
	}
	// else if(clientno == 7)
	if (clientno == 7.0f)
	{
		// return 128;
		return 128.0f;
	}
	// else if(clientno == 8)
	if (clientno == 8.0f)
	{
		// return 256;
		return 256.0f;
	}
	// else if(clientno == 9)
	if (clientno == 9.0f)
	{
		// return 512;
		return 512.0f;
	}
	// else if(clientno == 10)
	if (clientno == 10.0f)
	{
		// return 1024;
		return 1024.0f;
	}
	// else if(clientno == 11)
	if (clientno == 11.0f)
	{
		// return 2048;
		return 2048.0f;
	}
	// else if(clientno == 12)
	if (clientno == 12.0f)
	{
		// return 4096;
		return 4096.0f;
	}
	// else if(clientno == 13)
	if (clientno == 13.0f)
	{
		// return 8192;
		return 8192.0f;
	}
	// else if(clientno == 14)
	if (clientno == 14.0f)
	{
		// return 16384;
		return 16384.0f;
	}
	// else if(clientno == 15)
	if (clientno == 15.0f)
	{
		// return 32768;
		return 32768.0f;
	}
	// return 0;
	return 0.0f;
}

// frikbot/bot.qc:885
float ClientNextAvailable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientNextAvailable);
	float clientno;
	// clientno = max_clients;
	clientno = G->max_clients;
	// while(clientno > 0)
s428544:
	frame.loop ();
	if (clientno > 0.0f)
	{
		// clientno = clientno - 1;
		clientno = clientno - 1.0f;
		// if(!(active_clients & ClientBitFlag(clientno)))
		F (OFS_RETURN) = qc::ClientBitFlag (clientno);
		if (QI ((float)((int)G->active_clients & (int)F (OFS_RETURN))))
			goto s428544;
		// return clientno;
		return clientno;
	}
	// return -1;
	return -1.0f;
}

// frikbot/bot.qc:902
void DeveloperLightning (Ent e1, Ent e2, float flag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DeveloperLightning);
	// WriteByte(MSG_BROADCAST, 23);
	qc::WriteByte (G->cVR_OffHand, 23.0f);
	// if(flag)
	if (flag != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, 6);
		qc::WriteByte (G->cVR_OffHand, 6.0f);
		// else
		// WriteByte(MSG_BROADCAST, 13);
	}
	else
	{
		qc::WriteByte (G->cVR_OffHand, 13.0f);
		// WriteEntity(MSG_BROADCAST, e2);
	}
	qc::WriteEntity (G->cVR_OffHand, e2);
	// WriteVec3(MSG_BROADCAST, e1.origin);
	bi::WriteVec3 (G->cVR_OffHand, E (e1)->origin);
	// WriteVec3(MSG_BROADCAST, e2.origin);
	bi::WriteVec3 (G->cVR_OffHand, E (e2)->origin);
	// };
}

// frikbot/bot.qc:925
float FindAnotherColor (float tcolor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindAnotherColor);
	float bestbet, pcount, bestp, scolor;
	// float scolor = 0;
	scolor = 0.0f;
	// bestbet = -1;
	bestbet = -1.0f;
	// bestp = 16;
	bestp = 16.0f;
	// while(scolor < 14)
	for (;;)
	{
		frame.loop ();
		if (!(scolor < 14.0f))
			break;
		// if(scolor != tcolor)
		if (scolor != tcolor)
		{
			// b_temp2 = player_head;
			G->b_temp2 = G->player_head;
			// pcount = 0;
			pcount = 0.0f;
			// while(b_temp2 != world)
			for (;;)
			{
				frame.loop ();
				if (!(G->b_temp2 != G->world))
					break;
				// if(b_temp2.team == scolor + 1)
				if (E (G->b_temp2)->team == (scolor + 1.0f))
				{
					// pcount = pcount + 1;
					pcount = pcount + 1.0f;
				}
				// b_temp2 = b_temp2._next;
				G->b_temp2 = E (G->b_temp2)->_next;
			}
			// }
			// if((pcount < bestp) && pcount)
			if ((pcount < bestp) && pcount)
			{
				// bestbet = scolor;
				bestbet = scolor;
				// bestp = pcount;
				bestp = pcount;
			}
			// scolor = scolor + 1;
		}
		scolor = scolor + 1.0f;
	}
	// }
	// if(bestbet < 0)
	if (bestbet < 0.0f)
	{
		// bestbet = tcolor;
		bestbet = tcolor;
		// while (bestbet == tcolor)
		for (;;)
		{
			frame.loop ();
			if (!(bestbet == tcolor))
				break;
			// bestbet = floor(random() * 13);
			bestbet = qbi::floor (qbi::random () * 13.0f);
		}
		// }
	}
	// return bestbet;
	return bestbet;
}

// frikbot/bot.qc:969
Ent GetClientEntity (float num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GetClientEntity);
	int upsy;
	// upsy = world;
	upsy = G->world.ofs ();
	// num = num + 1;
	num = num + 1.0f;
	// while (num > 0)
	for (;;)
	{
		frame.loop ();
		if (!(num > 0.0f))
			break;
		// num = num - 1;
		num = num - 1.0f;
		// upsy = nextent(upsy);
		upsy = bi::nextent (Ent (upsy)).ofs ();
	}
	// }
	// return upsy;
	return Ent (upsy);
}

// frikbot/bot.qc:982
void BotConnect (float whichteam, float whatbot, float whatskill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotConnect);
	float f;
	int h, uself;
	// f = ClientNextAvailable();
	f = qc::ClientNextAvailable ();
	// uself = self;
	uself = G->self.ofs ();
	// if(f == -1)
	if (f == -1.0f)
	{
		// bprint("Unable to connect a bot, server is full.\n");
		bi::bprint (qstr::unable_to_connect_a_bot_server);
		// return;
		return;
	}
	// bot_count = bot_count + 1;
	G->bot_count = G->bot_count + 1.0f;
	// self = GetClientEntity(f);
	G->self = qc::GetClientEntity (f);
	// if(!saved_bots)
	if (!QI (G->saved_bots))
	{
		// bot_start_topic(1);
		qc::bot_start_topic (game::self (), 1.0f);
	}
	// self.b_clientno = f;
	game::self ().set (&qfields::b_clientno, f);
	// self.colormap = f + 1;
	game::self ().set (&qfields::colormap, f + 1.0f);
	// if(whatbot)
	if (whatbot != 0.0f)
	{
		// self.netname = BotName(whatbot);
		I (OFS_RETURN) = qc::BotName (game::self (), whatbot).id ();
		game::self ().set (&qfields::netname, game::Str (I (OFS_RETURN)));
		// else
		// self.netname = PickARandomName();
	}
	else
	{
		I (OFS_RETURN) = qc::PickARandomName (game::self ()).id ();
		game::self ().set (&qfields::netname, game::Str (I (OFS_RETURN)));
		// whatskill = rint(whatskill);
	}
	whatskill = qbi::rint (whatskill);
	// if(whatskill > 3)
	if (whatskill > 3.0f)
	{
		// whatskill = 3;
		whatskill = 3.0f;
		// else if(whatskill < 0)
	}
	else if (whatskill < 0.0f)
	{
		// whatskill = 0;
		whatskill = 0.0f;
	}
	// self.b_skill = whatskill;
	game::self ().set (&qfields::b_skill, whatskill);
	// if(teamplay && !coop)
	if (G->teamplay && (!G->coop))
	{
		// if(whichteam)
		if (whichteam != 0.0f)
		{
			// self.b_pants = FindAnotherColor(uself.team - 1);
			F (OFS_RETURN) = qc::FindAnotherColor (E (uself)->team - 1.0f);
			game::self ().set (&qfields::b_pants, F (OFS_RETURN));
			// else
			// self.b_pants = uself.team - 1;
		}
		else
		{
			game::self ().set (&qfields::b_pants, E (uself)->team - 1.0f);
			// self.b_shirt = self.b_pants;
		}
		game::self ().set (&qfields::b_shirt, E (G->self)->b_pants);
	}
	// self.team = self.b_pants + 1;
	game::self ().set (&qfields::team, E (G->self)->b_pants + 1.0f);
	// UpdateClient(self);
	qc::UpdateClient (G->self);
	// SetNewParms();
	qc::SetNewParms ();
	// botcarryparms(self); // QVR (MP bots phase 1): back on the next level of a coop game with what it had (as a player)
	bi::botcarryparms (G->self);
	// self.ishuman = 2;
	game::self ().set (&qfields::ishuman, 2.0f);
	// ClientConnect();
	qc::ClientConnect ();
	// PutClientInServer();
	qc::PutClientInServer ();
	// active_clients = active_clients | ClientBitFlag(f);
	F (OFS_RETURN) = qc::ClientBitFlag (f);
	G->active_clients = (float)((int)G->active_clients | (int)F (OFS_RETURN));
	// f = ClientBitFlag(self.b_num - 1);
	f = qc::ClientBitFlag (E (G->self)->b_num - 1.0f);
	// current_bots = current_bots | f;
	G->current_bots = (float)((int)G->current_bots | (int)f);
	// if(self.b_num <= 8)
	if (E (G->self)->b_num <= 8.0f)
	{
		// saved_skills1 = (saved_skills1 & (65536 - (3 * f)) | (self.b_skill * f));
		G->saved_skills1 = (float)((int)(float)((int)G->saved_skills1 & (int)(65536.0f - (3.0f * f))) |
		                           (int)(E (G->self)->b_skill * f));
		// else
		// f = ClientBitFlag(self.b_num - 9);
	}
	else
	{
		f = qc::ClientBitFlag (E (G->self)->b_num - 9.0f);
		// saved_skills2 = (saved_skills2 & (65536 - (3 * f)) | (self.b_skill * f));
		G->saved_skills2 = (float)((int)(float)((int)G->saved_skills2 & (int)(65536.0f - (3.0f * f))) |
		                           (int)(E (G->self)->b_skill * f));
		// h = ftos(current_bots);
	}
	h = bi::ftos (G->current_bots).id ();
	// cvar_set("scratch1", h);
	bi::cvar_set (qstr::scratch1, Str (h));
	// h = ftos(saved_skills1);
	h = bi::ftos (G->saved_skills1).id ();
	// cvar_set("scratch2", h);
	bi::cvar_set (qstr::scratch2, Str (h));
	// h = ftos(saved_skills2);
	h = bi::ftos (G->saved_skills2).id ();
	// cvar_set("scratch3", h);
	bi::cvar_set (qstr::scratch3, Str (h));
	// self = uself;
	G->self = Ent (uself);
	// };
}

// frikbot/bot.qc:1059
void BotDisconnect (Ent bot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotDisconnect);
	int h;
	// uself = self;
	// self = bot;
	const SelfScope selfScope (bot);
	// bot_count = bot_count - 1;
	G->bot_count = G->bot_count - 1.0f;
	// current_bots = current_bots - (current_bots & ClientBitFlag(self.b_num - 1));
	F (OFS_RETURN) = qc::ClientBitFlag (E (G->self)->b_num - 1.0f);
	G->current_bots = G->current_bots - (float)((int)G->current_bots & (int)F (OFS_RETURN));
	// h = ftos(current_bots);
	h = bi::ftos (G->current_bots).id ();
	// cvar_set("scratch1", h);
	bi::cvar_set (qstr::scratch1, Str (h));
	// ClientDisconnect();
	qc::ClientDisconnect (game::self ());
	// if(self.b_clientno != -1)
	if (E (G->self)->b_clientno != -1.0f)
	{
		// self.b_frags = self.frags = 0;
		game::self ().set (&qfields::frags, 0.0f);
		game::self ().set (&qfields::b_frags, 0.0f);
		// self.netname = "";
		game::self ().set (&qfields::netname, qstr::empty);
		// self.classname = "";
		game::self ().set (&qfields::classname, qstr::empty);
		// self.health = 0;
		game::self ().set (&qfields::health, 0.0f);
		// VR_ItemUtil_EntClearItems(self);
		qc::VR_ItemUtil_EntClearItems (G->self);
		// self.armorvalue = 0;
		game::self ().set (&qfields::armorvalue, 0.0f);
		// self.weaponmodel = "";
		game::self ().set (&qfields::weaponmodel, qstr::empty);
		// self.b_pants = 0;
		game::self ().set (&qfields::b_pants, 0.0f);
		// self.b_shirt = 0;
		game::self ().set (&qfields::b_shirt, 0.0f);
		// self.ammo_shells = self.ammo_nails = self.ammo_rockets = self.ammo_cells = 0;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		game::self ().set (&qfields::ammo_rockets, 0.0f);
		game::self ().set (&qfields::ammo_nails, 0.0f);
		game::self ().set (&qfields::ammo_shells, 0.0f);
		// UpdateClient(self);
		qc::UpdateClient (G->self);
		// active_clients = active_clients - (active_clients & ClientBitFlag(self.b_clientno));
		F (OFS_RETURN) = qc::ClientBitFlag (E (G->self)->b_clientno);
		G->active_clients = G->active_clients - (float)((int)G->active_clients & (int)F (OFS_RETURN));
		// self.b_clientno = -1;
		game::self ().set (&qfields::b_clientno, -1.0f);
	}
	// self = uself;
	// };
}

// frikbot/bot.qc:1104
void BotInvalidClientNo (float clientno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotInvalidClientNo);
	const Ent self = game::self ();
	int bot;
	// bot = GetClientEntity(clientno);
	bot = qc::GetClientEntity (clientno).ofs ();
	// if(bot.b_clientno > 0)
	if (E (bot)->b_clientno > 0.0f)
	{
		// if(active_clients & ClientBitFlag(self.b_clientno))
		F (OFS_RETURN) = qc::ClientBitFlag (self->b_clientno);
		if ((float)((int)G->active_clients & (int)F (OFS_RETURN)) != 0.0f)
		{
			// bot.b_clientno = -1;
			Ent (bot).set (&qfields::b_clientno, -1.0f);
			// BotDisconnect(bot);
			qc::BotDisconnect (Ent (bot));
			// active_clients = active_clients | ClientBitFlag(self.b_clientno);
			F (OFS_RETURN) = qc::ClientBitFlag (self->b_clientno);
			G->active_clients = (float)((int)G->active_clients | (int)F (OFS_RETURN));
			// BotConnect(0, bot.b_num, bot.b_skill);
			qc::BotConnect (0.0f, E (bot)->b_num, E (bot)->b_skill);
			// return;
			return;
		}
		// };
	}
}

// frikbot/bot.qc:1129
void LoadWaypoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LoadWaypoint);
	float r;
	int tep;
	glm::vec3 org;
	// org_x = cvar_hget(cvarh_saved1);
	org.x = qbi::cvar_hget (G->cvarh_saved1);
	// org_y = cvar_hget(cvarh_saved2);
	org.y = qbi::cvar_hget (G->cvarh_saved2);
	// org_z = cvar_hget(cvarh_saved3);
	org.z = qbi::cvar_hget (G->cvarh_saved3);
	// tep = make_waypoint(org);
	tep = qc::make_waypoint (org).ofs ();
	// r = cvar_hget(cvarh_saved4);
	r = qbi::cvar_hget (G->cvarh_saved4);
	// tep.b_aiflags = floor(r / 4);
	Ent (tep).set (&qfields::b_aiflags, qbi::floor (r / 4.0f));
	// tep.b_pants = cvar_hget(cvarh_scratch1);
	Ent (tep).set (&qfields::b_pants, qbi::cvar_hget (G->cvarh_scratch1));
	// tep.b_skill = cvar_hget(cvarh_scratch2);
	Ent (tep).set (&qfields::b_skill, qbi::cvar_hget (G->cvarh_scratch2));
	// tep.b_shirt = cvar_hget(cvarh_scratch3);
	Ent (tep).set (&qfields::b_shirt, qbi::cvar_hget (G->cvarh_scratch3));
	// tep.b_frags = cvar_hget(cvarh_scratch4);
	Ent (tep).set (&qfields::b_frags, qbi::cvar_hget (G->cvarh_scratch4));
	// };
}

// frikbot/bot.qc:1149
void bot_return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_return);
	// if(time > 2)
	if (G->time > 2.0f)
	{
		// if((waypoint_mode == WM_DYNAMIC) || (waypoint_mode == WM_LOADED))
		if ((G->waypoint_mode == G->TRUE_) || (G->waypoint_mode == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
		{
			// if(saved_bots & 1) BotConnect(0, 1, saved_skills1 & 3);
			if ((float)((int)G->saved_bots & (int)1.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 1.0f, (float)((int)G->saved_skills1 & (int)3.0f));
			}
			// if(saved_bots & 2) BotConnect(0, 2, (saved_skills1 & 12) / 4);
			if ((float)((int)G->saved_bots & (int)2.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 2.0f, (float)((int)G->saved_skills1 & (int)12.0f) / 4.0f);
			}
			// if(saved_bots & 4) BotConnect(0, 3, (saved_skills1 & 48) / 16);
			if ((float)((int)G->saved_bots & (int)4.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 3.0f, (float)((int)G->saved_skills1 & (int)48.0f) / 16.0f);
			}
			// if(saved_bots & 8) BotConnect(0, 4, (saved_skills1 & 192) / 64);
			if ((float)((int)G->saved_bots & (int)8.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 4.0f, (float)((int)G->saved_skills1 & (int)192.0f) / 64.0f);
			}
			// if(saved_bots & 16) BotConnect(0, 5, (saved_skills1 & 768) / 256);
			if ((float)((int)G->saved_bots & (int)16.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 5.0f, (float)((int)G->saved_skills1 & (int)768.0f) / 256.0f);
			}
			// if(saved_bots & 32) BotConnect(0, 6, (saved_skills1 & 3072) / 1024);
			if ((float)((int)G->saved_bots & (int)32.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 6.0f, (float)((int)G->saved_skills1 & (int)3072.0f) / 1024.0f);
			}
			// if(saved_bots & 64) BotConnect(0, 7, (saved_skills1 & 12288) / 4096);
			if ((float)((int)G->saved_bots & (int)64.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 7.0f, (float)((int)G->saved_skills1 & (int)12288.0f) / 4096.0f);
			}
			// if(saved_bots & 128) BotConnect(0, 8, (saved_skills1 & 49152) / 16384);
			if ((float)((int)G->saved_bots & (int)128.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 8.0f, (float)((int)G->saved_skills1 & (int)49152.0f) / 16384.0f);
			}
			// if(saved_bots & 256) BotConnect(0, 9, saved_skills2 & 3);
			if ((float)((int)G->saved_bots & (int)256.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 9.0f, (float)((int)G->saved_skills2 & (int)3.0f));
			}
			// if(saved_bots & 512) BotConnect(0, 10, (saved_skills2 & 12) / 4);
			if ((float)((int)G->saved_bots & (int)512.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 10.0f, (float)((int)G->saved_skills2 & (int)12.0f) / 4.0f);
			}
			// if(saved_bots & 1024) BotConnect(0, 11, (saved_skills2& 48) / 16);
			if ((float)((int)G->saved_bots & (int)1024.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 11.0f, (float)((int)G->saved_skills2 & (int)48.0f) / 16.0f);
			}
			// if(saved_bots & 2048) BotConnect(0, 12, (saved_skills2 & 192) / 64);
			if ((float)((int)G->saved_bots & (int)2048.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 12.0f, (float)((int)G->saved_skills2 & (int)192.0f) / 64.0f);
			}
			// if(saved_bots & 4096) BotConnect(0, 13, (saved_skills2 & 768) / 256);
			if ((float)((int)G->saved_bots & (int)4096.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 13.0f, (float)((int)G->saved_skills2 & (int)768.0f) / 256.0f);
			}
			// if(saved_bots & 8192) BotConnect(0, 14, (saved_skills2 & 3072) / 1024);
			if ((float)((int)G->saved_bots & (int)8192.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 14.0f, (float)((int)G->saved_skills2 & (int)3072.0f) / 1024.0f);
			}
			// if(saved_bots & 16384) BotConnect(0, 15, (saved_skills2 & 12288) / 4096);
			if ((float)((int)G->saved_bots & (int)16384.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 15.0f, (float)((int)G->saved_skills2 & (int)12288.0f) / 4096.0f);
			}
			// if(saved_bots & 32768) BotConnect(0, 16, (saved_skills2 & 49152) / 16384);
			if ((float)((int)G->saved_bots & (int)32768.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 16.0f, (float)((int)G->saved_skills2 & (int)49152.0f) / 16384.0f);
			}
			// saved_bots = 0;
			G->saved_bots = 0.0f;
		}
		// };
	}
}

// frikbot/bot.qc:1179
void WaypointWatch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaypointWatch);
	float bigboobs;
	int h;
	// if(framecount < 4)
	if (G->framecount < 4.0f)
	{
		// return;
		return;
	}
	// if(max_clients < 2)
	if (G->max_clients < 2.0f)
	{
		// return;
		return;
	}
	// if(waypoint_mode != WM_UNINIT)
	if (G->waypoint_mode != G->cVR_OffHand)
	{
		// bigboobs = cvar_hget(cvarh_saved4);
		bigboobs = qbi::cvar_hget (G->cvarh_saved4);
		// if(bigboobs != 0)
		if (!(bigboobs != 0.0f))
		{
			return;
		}
		// if((bigboobs & 3) == 1)
		if ((float)((int)bigboobs & (int)3.0f) == 1.0f)
		{
			// ClearAllWays();
			qc::ClearAllWays ();
			// else if((bigboobs & 3) == 3)
		}
		else if ((float)((int)bigboobs & (int)3.0f) == 3.0f)
		{
			// FixWaypoints();
			qc::FixWaypoints ();
			// h = ftos(b_options);
			h = bi::ftos (G->b_options).id ();
			// cvar_set("saved1", h);
			bi::cvar_set (qstr::saved1, Str (h));
			// cvar_set("saved4", "0");
			bi::cvar_set (qstr::saved4, qstr::n0);
			// cvar_set("scratch1", "0");
			bi::cvar_set (qstr::scratch1, qstr::n0);
			// waypoint_mode = WM_LOADED;
			G->waypoint_mode = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			// return;
			return;
		}
		// LoadWaypoint();
		qc::LoadWaypoint ();
		// waypoint_mode = WM_LOADING;
		G->waypoint_mode = G->VR_ATT_DAGGER_;
		// cvar_set("saved4", "0");
		bi::cvar_set (qstr::saved4, qstr::n0);
		// };
		return;
	}
	// b_options = cvar_hget(cvarh_saved1);
	G->b_options = qbi::cvar_hget (G->cvarh_saved1);
	// if(coop || (b_options & OPT_SAVEBOTS))
	if (G->coop || (float)((int)G->b_options & (int)G->TRUE_))
	{
		// saved_bots = cvar_hget(cvarh_scratch1);
		G->saved_bots = qbi::cvar_hget (G->cvarh_scratch1);
		// saved_skills1 = cvar_hget(cvarh_scratch2);
		G->saved_skills1 = qbi::cvar_hget (G->cvarh_scratch2);
		// saved_skills2 = cvar_hget(cvarh_scratch3);
		G->saved_skills2 = qbi::cvar_hget (G->cvarh_scratch3);
	}
	// cvar_set("saved4", "0");
	bi::cvar_set (qstr::saved4, qstr::n0);
	// if(max_clients > 1)
	if (G->max_clients > 1.0f)
	{
		// localcmd("exec maps/");
		bi::localcmd (qstr::exec_maps);
		// localcmd(mapname);
		bi::localcmd (G->mapname);
		// localcmd(".way\n");
		bi::localcmd (qstr::way_nl);
		// waypoint_mode = WM_DYNAMIC;
		G->waypoint_mode = G->TRUE_;
		// bot_map_load();
		qc::bot_map_load ();
		// };
		return;
	}
	// waypoint_mode = WM_LOADED;
	G->waypoint_mode = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// };
}

// frikbot/bot.qc:1233
void BotFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotFrame);
	float num;
	// sv_maxspeed = cvar_hget(cvarh_sv_maxspeed);
	G->sv_maxspeed = qbi::cvar_hget (G->cvarh_sv_maxspeed);
	// sv_gravity = cvar_hget(cvarh_sv_gravity);
	G->sv_gravity = qbi::cvar_hget (G->cvarh_sv_gravity);
	// sv_friction = cvar_hget(cvarh_sv_friction);
	G->sv_friction = qbi::cvar_hget (G->cvarh_sv_friction);
	// sv_accelerate = cvar_hget(cvarh_sv_accelerate);
	G->sv_accelerate = qbi::cvar_hget (G->cvarh_sv_accelerate);
	// sv_stopspeed = cvar_hget(cvarh_sv_stopspeed);
	G->sv_stopspeed = qbi::cvar_hget (G->cvarh_sv_stopspeed);
	// real_frametime = frametime; // in NQ this is alright
	G->real_frametime = G->frametime;
	// self = nextent(world);
	G->self = Ent (bi::nextent (G->world).ofs ());
	// num = 0;
	num = 0.0f;
	// while (num < max_clients)
	for (;;)
	{
		frame.loop ();
		if (!(num < G->max_clients))
			break;
		// if(self.ishuman == FALSE)
		if (E (G->self)->ishuman == G->cVR_OffHand)
		{
			// if(active_clients & ClientBitFlag(num))
			F (OFS_RETURN) = qc::ClientBitFlag (num);
			if ((float)((int)G->active_clients & (int)F (OFS_RETURN)) != 0.0f)
			{
				// frik_obstacles();
				qc::frik_obstacles (game::self ());
				// if(self.vr_botreach.flags & FL_CLIENT)
				if ((float)((int)E (E (G->self)->vr_botreach)->flags & (int)G->FL_CLIENT_) != 0.0f)
				{
					// self.keys = 0; // QVR: its hand on a player's weapon: it stands to take hold (MP B11 part 4)
					game::self ().set (&qfields::keys, 0.0f);
				}
				// CL_KeyMove();
				qc::CL_KeyMove (game::self ());
				// bot_setvrfields();
				qc::bot_setvrfields ();
				// bot_pmove = botmovethink(self.movevect); // QVR: its stick as a player's move (vr_pmove.cpp)
				G->bot_pmove = bi::botmovethink (E (G->self)->movevect);
				// SV_ClientThink();
				qc::SV_ClientThink (game::self ());
				// SV_Physics_Client();
				qc::SV_Physics_Client ();
			}
			// self = nextent(self);
		}
		G->self = Ent (bi::nextent (G->self).ofs ());
		// num = num + 1;
		num = num + 1.0f;
	}
	// }
	// WaypointWatch();
	qc::WaypointWatch ();
	// if(saved_bots)
	if (G->saved_bots != 0.0f)
	{
		// bot_return();
		qc::bot_return ();
	}
	// };
}

// frikbot/bot.qc:1285
void BotImpulses ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotImpulses);
	float f;
	// if(self.impulse == 100)
	switch (qcpp_case (E (G->self)->impulse))
	{
		case 100:
			// f = cvar_hget(cvarh_skill);
			f = qbi::cvar_hget (G->cvarh_skill);
			// BotConnect(0, 0, f);
			qc::BotConnect (0.0f, 0.0f, f);
			// else if(self.impulse == 101)
			break;
		case 101:
			// f = cvar_hget(cvarh_skill);
			f = qbi::cvar_hget (G->cvarh_skill);
			// BotConnect(1, 0, f);
			qc::BotConnect (1.0f, 0.0f, f);
			// else if(self.impulse == 102)
			break;
		case 102:
			// KickABot();
			qc::KickABot ();
			// else if(self.impulse == 103)
			break;
		case 103:
			// botcam_u();
			qc::botcam_u ();
			// else if(self.impulse == 104)
			break;
		case 104:
			// bot_way_edit();
			qc::bot_way_edit ();
			// else
			// return;
			break;
		default:
			return;
			// self.impulse = 0;
			break;
	}
	game::self ().set (&qfields::impulse, 0.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void bot_map_load ()
{
	float* const qg = qcvm->globals;
	qc::bot_map_load ();
	QCPP_DONEG ();
}
void stuffcmd ()
{
	float* const qg = qcvm->globals;
	qc::stuffcmd (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void setspawnparms ()
{
	float* const qg = qcvm->globals;
	qc::setspawnparms (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void sprint ()
{
	float* const qg = qcvm->globals;
	qc::sprint (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void centerprint ()
{
	float* const qg = qcvm->globals;
	qc::centerprint (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void aim ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::aim (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void bot_heard ()
{
	float* const qg = qcvm->globals;
	qc::bot_heard (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void sound ()
{
	float* const qg = qcvm->globals;
	qc::sound (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void sound_pitch ()
{
	float* const qg = qcvm->globals;
	qc::sound_pitch (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void WriteByte ()
{
	float* const qg = qcvm->globals;
	qc::WriteByte (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void WriteChar ()
{
	float* const qg = qcvm->globals;
	qc::WriteChar (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void WriteShort ()
{
	float* const qg = qcvm->globals;
	qc::WriteShort (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void WriteLong ()
{
	float* const qg = qcvm->globals;
	qc::WriteLong (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void WriteCoord ()
{
	float* const qg = qcvm->globals;
	qc::WriteCoord (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void WriteAngle ()
{
	float* const qg = qcvm->globals;
	qc::WriteAngle (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void WriteString ()
{
	float* const qg = qcvm->globals;
	qc::WriteString (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void WriteEntity ()
{
	float* const qg = qcvm->globals;
	qc::WriteEntity (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void botcam ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::botcam (game::self ());
}
void botcam_u ()
{
	float* const qg = qcvm->globals;
	qc::botcam_u ();
	QCPP_DONEG ();
}
void ClientFixRankings ()
{
	float* const qg = qcvm->globals;
	qc::ClientFixRankings (game::self ());
	QCPP_DONEG ();
}
void ClientInRankings ()
{
	float* const qg = qcvm->globals;
	qc::ClientInRankings ();
	QCPP_DONEG ();
}
void ClientDisconnected ()
{
	float* const qg = qcvm->globals;
	qc::ClientDisconnected (game::self ());
	QCPP_DONEG ();
}
void BotPreFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::BotPreFrame (game::self ());
}
void BotPostFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::BotPostFrame ();
}
void BotSay ()
{
	float* const qg = qcvm->globals;
	qc::BotSay (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void BotSayInit ()
{
	float* const qg = qcvm->globals;
	qc::BotSayInit (game::self ());
	QCPP_DONEG ();
}
void BotSay2 ()
{
	float* const qg = qcvm->globals;
	qc::BotSay2 (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void BotSayTeam ()
{
	float* const qg = qcvm->globals;
	qc::BotSayTeam (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void BotInit ()
{
	float* const qg = qcvm->globals;
	qc::BotInit ();
	QCPP_DONEG ();
}
void UpdateClient ()
{
	float* const qg = qcvm->globals;
	qc::UpdateClient (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ClientBitFlag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ClientBitFlag (F (OFS_PARM0));
}
void ClientNextAvailable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ClientNextAvailable ();
}
void DeveloperLightning ()
{
	float* const qg = qcvm->globals;
	qc::DeveloperLightning (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void FindAnotherColor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::FindAnotherColor (F (OFS_PARM0));
}
void GetClientEntity ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::GetClientEntity (F (OFS_PARM0)).ofs ();
}
void BotConnect ()
{
	float* const qg = qcvm->globals;
	qc::BotConnect (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void BotDisconnect ()
{
	float* const qg = qcvm->globals;
	qc::BotDisconnect (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void BotInvalidClientNo ()
{
	float* const qg = qcvm->globals;
	qc::BotInvalidClientNo (F (OFS_PARM0));
	QCPP_DONEG ();
}
void LoadWaypoint ()
{
	float* const qg = qcvm->globals;
	qc::LoadWaypoint ();
	QCPP_DONEG ();
}
void bot_return ()
{
	float* const qg = qcvm->globals;
	qc::bot_return ();
	QCPP_DONEG ();
}
void WaypointWatch ()
{
	float* const qg = qcvm->globals;
	qc::WaypointWatch ();
	QCPP_DONEG ();
}
void BotFrame ()
{
	float* const qg = qcvm->globals;
	qc::BotFrame ();
	QCPP_DONEG ();
}
void BotImpulses ()
{
	float* const qg = qcvm->globals;
	qc::BotImpulses ();
	QCPP_DONEG ();
}
} // namespace qct
