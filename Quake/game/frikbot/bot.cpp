// bot.cpp -- the game code of QuakeC's frikbot/bot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/frikbot.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "gview/frikbot/bot.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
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
	if (QCPP_SEQ (G->mapname, qstr::dm1))
	{
		qc::map_dm1 ();
		return;
	}
	if (QCPP_SEQ (G->mapname, qstr::dm2))
	{
		qc::map_dm2 ();
		return;
	}
	if (QCPP_SEQ (G->mapname, qstr::dm3))
	{
		qc::map_dm3 ();
		return;
	}
	if (QCPP_SEQ (G->mapname, qstr::dm4))
	{
		qc::map_dm4 ();
		return;
	}
	if (QCPP_SEQ (G->mapname, qstr::dm5))
	{
		qc::map_dm5 ();
		return;
	}
	if (QCPP_SEQ (G->mapname, qstr::dm6))
	{
		qc::map_dm6 ();
	}
}

// frikbot/bot.qc:344
void stuffcmd (Ent client, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stuffcmd);
	if (E (client)->ishuman == 1.0f)
	{
		bi::frik_stuffcmd (client, s.id ());
	}
	G->b_temp1 = G->player_head;
	while (frame.turn () && G->b_temp1)
	{
		if (QCPP_SEQ (E (G->b_temp1)->classname, qstr::botcam))
		{
			if ((E (G->b_temp1)->enemy == client) && E (G->b_temp1)->ishuman)
			{
				bi::frik_stuffcmd (G->b_temp1, s.id ());
			}
		}
		G->b_temp1 = E (G->b_temp1)->_next;
	}
}

// frikbot/bot.qc:361
void setspawnparms (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setspawnparms);
	if (E (e)->ishuman == 1.0f)
	{
		bi::frik_setspawnparms (e);
		return;
	}
	G->b_temp1 = G->player_head;
	while (frame.turn () && G->b_temp1)
	{
		if (E (G->b_temp1)->ishuman != 0.0f)
		{
			bi::frik_setspawnparms (G->b_temp1);
			return;
		}
		G->b_temp1 = E (G->b_temp1)->_next;
	}
	qc::SetNewParms ();
}

// frikbot/bot.qc:380
void sprint (Ent client, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sprint);
	if (E (client)->ishuman == 1.0f)
	{
		bi::frik_sprint (client, s.id ());
	}
	G->b_temp1 = G->player_head;
	while (frame.turn () && G->b_temp1)
	{
		if (QCPP_SEQ (E (G->b_temp1)->classname, qstr::botcam))
		{
			if ((E (G->b_temp1)->enemy == client) && E (G->b_temp1)->ishuman)
			{
				bi::frik_sprint (G->b_temp1, s.id ());
			}
		}
		G->b_temp1 = E (G->b_temp1)->_next;
	}
}

// frikbot/bot.qc:397
void centerprint (Ent client, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::centerprint);
	if (E (client)->ishuman == 1.0f)
	{
		bi::frik_centerprint (client, s.id ());
	}
	G->b_temp1 = G->player_head;
	while (frame.turn () && G->b_temp1)
	{
		if (QCPP_SEQ (E (G->b_temp1)->classname, qstr::botcam))
		{
			if ((E (G->b_temp1)->enemy == client) && E (G->b_temp1)->ishuman)
			{
				bi::frik_centerprint (G->b_temp1, s.id ());
			}
		}
		G->b_temp1 = E (G->b_temp1)->_next;
	}
}

// frikbot/bot.qc:414
glm::vec3 aim (Ent e, float sped)
{
	QCPP_VM ();
	const FnFrame frame (fnum::aim);
	e.set (&qfields::missile_speed, sped);
	return bi::frik_aim (e.ofs (), sped);
}

// frikbot/bot.qc:421
void bot_heard (Ent e, Str samp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_heard);
	if (QCPP_SEQ (samp, qstr::items_inv3_wav))
	{
		return;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::player))
	{
		e.set (&qfields::b_sound, G->time + 1.0f);
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		G->other.set (&qfields::b_sound, G->time + 1.0f);
	}
}

// frikbot/bot.qc:431
void sound (Ent e, float chan, Str samp, float vol, float atten)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sound);
	bi::frik_sound (e.ofs (), chan, samp.id (), vol, atten);
	qc::bot_heard (e, samp);
}

// frikbot/bot.qc:439
void sound_pitch (Ent e, float chan, Str samp, float vol, float atten, float xPitch)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sound_pitch);
	bi::frik_sound_pitch (e.ofs (), chan, samp.id (), vol, atten, xPitch);
	qc::bot_heard (e, samp);
}

// frikbot/bot.qc:500
float botcam (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::botcam);
	if (QI (QCPP_SNE (self->classname, qstr::botcam)))
	{
		return 0.0f;
	}
	bi::setorigin (self, E (self->enemy)->origin);
	self.set (&qfields::items, E (self->enemy)->items);
	self.set (&qfields::weapon, E (self->enemy)->weapon);
	self.set (&qfields::weaponmodel, E (self->enemy)->weaponmodel);
	self.set (&qfields::currentammo, E (self->enemy)->currentammo);
	self.set (&qfields::weaponframe, E (self->enemy)->weaponframe);
	self.set (&qfields::ammo_shells, E (self->enemy)->ammo_shells);
	self.set (&qfields::ammo_nails, E (self->enemy)->ammo_nails);
	self.set (&qfields::ammo_rockets, E (self->enemy)->ammo_rockets);
	self.set (&qfields::ammo_cells, E (self->enemy)->ammo_cells);
	glm::vec3 v0 = E (self->enemy)->view_ofs;
	self.set (&qfields::view_ofs, v0);
	self.set (&qfields::health, E (self->enemy)->health);
	self.set (&qfields::armorvalue, E (self->enemy)->armorvalue);
	self.set (&qfields::dmg_take, E (self->enemy)->dmg_take);
	self.set (&qfields::dmg_save, E (self->enemy)->dmg_save);
	self.set (&qfields::dmg_inflictor, E (self->enemy)->dmg_inflictor);
	v0 = E (self->enemy)->punchangle;
	self.set (&qfields::punchangle, v0);
	self.set (&qfields::deadflag, E (self->enemy)->deadflag);
	const to::Whom them = to::one (self);
	qc::WriteByte (them, 5.0f);
	qc::WriteEntity (them, self->enemy);
	qc::WriteByte (them, 10.0f);
	qc::WriteAngle (them, E (self->enemy)->v_angle.x);
	qc::WriteAngle (them, E (self->enemy)->v_angle.y);
	qc::WriteAngle (them, E (self->enemy)->v_angle.z);
	self.set (&qfields::modelindex, 0.0f);
	self.set (&qfields::impulse, 0.0f);
	return 1.0f;
}

// frikbot/bot.qc:535
void botcam_u ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::botcam_u);
	if (QI (QCPP_SNE (E (G->self)->classname, qstr::botcam)))
	{
		game::self ().set (&qfields::enemy, G->player_head);
	}
	else
	{
		do
		{
			frame.loop ();
			game::self ().set (&qfields::enemy, E (E (G->self)->enemy)->_next);
		} while (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::botcam));
	}
	if (E (G->self)->enemy == G->self)
	{
		do
		{
			frame.loop ();
			game::self ().set (&qfields::enemy, E (E (G->self)->enemy)->_next);
		} while (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::botcam));
	}
	game::self ().set (&qfields::classname, qstr::botcam);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	if (!E (G->self)->enemy)
	{
		qc::sprint (G->self, qstr::no_one_left_to_track_nl);
		const to::Whom them = to::one (G->self);
		qc::WriteByte (them, 5.0f);
		qc::WriteEntity (them, G->self);
		qc::PutClientInServer ();
		return;
	}
	if (!QI (E (E (G->self)->enemy)->ishuman))
	{
		Ent (E (G->self)->enemy).set (&qfields::dmg_take, 0.0f);
		Ent (E (G->self)->enemy).set (&qfields::dmg_save, 0.0f);
	}
	qc::sprint (G->self, qstr::now_tracking);
	qc::sprint (G->self, Str (QI (E (E (G->self)->enemy)->netname.bits ())));
	qc::sprint (G->self, qstr::nl);
}

// frikbot/bot.qc:589
void ClientFixRankings (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientFixRankings);
	float t1 = F (86398); // (read before written on a path: the VM's slot)
	if (self->switch_wallhug > G->time)
	{
		return;
	}
	self.set (&qfields::switch_wallhug, 0.0f);
	G->b_temp2 = Ent (bi::nextent (G->world).ofs ());
	float cno = 0.0f;
	while (frame.turn () && (cno < G->max_clients))
	{
		float t0 = !E (G->b_temp2)->ishuman;
		if (QI (t0))
		{
			float t90 = qc::ClientBitFlag (cno);
			t1 = (float)((int)G->active_clients & (int)t90);
		}
		if (t0 && t1)
		{
			qc::UpdateClient (G->b_temp2);
		}
		cno = cno + 1.0f;
		G->b_temp2 = Ent (bi::nextent (G->b_temp2).ofs ());
	}
}

// frikbot/bot.qc:609
void ClientInRankings ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientInRankings);
	const Ent self = game::self ();
	int t1 = I (86398); // (read before written on a path: the VM's slot)
	float cno = self->colormap - 1.0f;
	qc::BotInvalidClientNo (cno);
	if (G->player_head)
	{
		G->player_head.set (&qfields::_last, G->self);
	}
	self.set (&qfields::_next, G->player_head);
	self.set (&qfields::_last, G->world);
	G->player_head = G->self;
	if (!self->phys_obj)
	{
		G->b_temp2 = G->phys_head;
		while (frame.turn ())
		{
			float t0 = G->b_temp2 != G->world;
			if (QI (t0))
			{
				t1 = QI (E (G->b_temp2)->owner != G->self);
			}
			if (!(t0 && QF (t1)))
				break;
			G->b_temp2 = E (G->b_temp2)->_next;
		}
		self.set (&qfields::phys_obj, G->b_temp2);
	}
	if (self->ishuman == 2.0f)
	{
		self.set (&qfields::ishuman, 0.0f);
		return;
	}
	float t90 = qc::ClientBitFlag (cno);
	G->active_clients = (float)((int)G->active_clients | (int)t90);
	self.set (&qfields::b_clientno, cno);
	self.set (&qfields::ishuman, 1.0f);
	self.set (&qfields::switch_wallhug, G->time + 1.0f);
}

// frikbot/bot.qc:644
void ClientDisconnected (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientDisconnected);
	if (G->player_head == self)
	{
		G->player_head = self->_next;
	}
	if (self->_next)
	{
		self->_next.set (&qfields::_last, self->_last);
	}
	if (self->_last)
	{
		self->_last.set (&qfields::_next, self->_next);
	}
	float t90 = qc::ClientBitFlag (self->b_clientno);
	G->active_clients = G->active_clients - (float)((int)G->active_clients & (int)t90);
}

// frikbot/bot.qc:663
float BotPreFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotPreFrame);
	if (self->b_clientno == -1.0f)
	{
		return 1.0f;
	}
	if (self->ishuman != 0.0f)
	{
		if (self->switch_wallhug != 0.0f)
		{
			qc::ClientFixRankings (self);
		}
		if (QCPP_SEQ (self->classname, qstr::botcam))
		{
			return 1.0f;
		}
	}
	if (self->b_frags != self->frags)
	{
		if (self->b_frags > self->frags)
		{
			if (bi::pointcontents (self->origin) == qk::CONTENT_LAVA)
			{
				qc::bot_start_topic (self, 10.0f);
			}
			else
			{
				qc::bot_start_topic (self, 9.0f);
			}
		}
		else
		{
			qc::bot_start_topic (self, 2.0f);
		}
		self.set (&qfields::b_frags, self->frags);
	}
	qc::DynamicWaypoint (self);
	return 0.0f;
}

// frikbot/bot.qc:693
float BotPostFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotPostFrame);
	if (E (G->self)->b_clientno == -1.0f)
	{
		return 1.0f;
	}
	if (E (G->self)->ishuman != 0.0f)
	{
		if (G->waypoint_mode > qk::WM_LOADED)
		{
			qc::bot_menu_display ();
		}
		qc::BotImpulses ();
		if (qc::botcam (game::self ()) != 0.0f)
		{
			return 1.0f;
		}
	}
	qc::bot_setvrfields ();
	return 0.0f;
}

// frikbot/bot.qc:722
void BotSay (Ent self, Str h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotSay);
	qc::WriteByte (to::everyone (), 8.0f);
	qc::WriteByte (to::everyone (), 1.0f);
	qc::WriteString (to::everyone (), self->netname);
	qc::WriteByte (to::everyone (), 8.0f);
	qc::WriteByte (to::everyone (), 2.0f);
	qc::WriteString (to::everyone (), h);
}

// frikbot/bot.qc:731
void BotSayInit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotSayInit);
	qc::WriteByte (to::everyone (), 8.0f);
	qc::WriteByte (to::everyone (), 1.0f);
	qc::WriteString (to::everyone (), self->netname);
}

// frikbot/bot.qc:737
void BotSay2 (Str h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotSay2);
	qc::WriteByte (to::everyone (), 8.0f);
	qc::WriteByte (to::everyone (), 2.0f);
	qc::WriteString (to::everyone (), h);
}

// frikbot/bot.qc:743
void BotSayTeam (Ent self, Str h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotSayTeam);
	if (!QI (G->teamplay))
	{
		return;
	}
	int t = G->player_head.ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->team == self->team)
		{
			const to::Whom them = to::one (Ent (t));
			qc::WriteByte (them, 8.0f);
			qc::WriteByte (them, 1.0f);
			qc::WriteByte (them, 40.0f);
			qc::WriteString (them, self->netname);
			qc::WriteByte (them, 8.0f);
			qc::WriteByte (them, 2.0f);
			qc::WriteByte (them, 41.0f);
			qc::WriteString (them, h);
		}
		t = E (t)->_next.ofs ();
	}
}

// frikbot/bot.qc:775
void BotInit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotInit);
	int ent = bi::nextent (G->world).ofs ();
	G->max_clients = 0.0f;
	while (frame.turn () && (ent != G->world.ofs ()))
	{
		G->max_clients = G->max_clients + 1.0f;
		ent = bi::nextent (Ent (ent)).ofs ();
	}
	if (G->max_clients > 16.0f)
	{
		G->max_clients = 16.0f;
	}
	ent = bi::nextent (G->world).ofs ();
	int fisent = G->world.ofs ();
	float numents = 0.0f;
	while (frame.turn () && (numents < G->max_clients))
	{
		G->phys_head = Ent (bi::spawn ().ofs ());
		if (fisent)
		{
			Ent (fisent).set (&qfields::_next, G->phys_head);
		}
		G->phys_head.set (&qfields::_last, Ent (fisent));
		fisent = G->phys_head.ofs ();
		Ent (ent).set (&qfields::phys_obj, G->phys_head);
		G->phys_head.set (&qfields::classname, qstr::phys_obj);
		G->phys_head.set (&qfields::owner, Ent (ent));
		numents = numents + 1.0f;
		ent = bi::nextent (Ent (ent)).ofs ();
	}
	bi::precache_model (qstr::progs_s_light_spr);
	bi::precache_model (qstr::progs_s_bubble_spr);
}

// frikbot/bot.qc:834
void UpdateClient (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UpdateClient);
	qc::WriteByte (to::everyone (), qk::SVC_UPDATENAME);
	qc::WriteByte (to::everyone (), E (who)->b_clientno);
	qc::WriteString (to::everyone (), E (who)->netname);
	qc::WriteByte (to::everyone (), qk::SVC_UPDATECOLORS);
	qc::WriteByte (to::everyone (), E (who)->b_clientno);
	qc::WriteByte (to::everyone (), (E (who)->b_shirt * 16.0f) + E (who)->b_pants);
	qc::WriteByte (to::everyone (), qk::SVC_UPDATEFRAGS);
	qc::WriteByte (to::everyone (), E (who)->b_clientno);
	qc::WriteShort (to::everyone (), E (who)->frags);
}

// frikbot/bot.qc:847
float ClientBitFlag (float clientno)
{
	const FnFrame frame (fnum::ClientBitFlag);
	if (clientno == 0.0f)
	{
		return 1.0f;
	}
	if (clientno == 1.0f)
	{
		return 2.0f;
	}
	if (clientno == 2.0f)
	{
		return 4.0f;
	}
	if (clientno == 3.0f)
	{
		return 8.0f;
	}
	if (clientno == 4.0f)
	{
		return 16.0f;
	}
	if (clientno == 5.0f)
	{
		return 32.0f;
	}
	if (clientno == 6.0f)
	{
		return 64.0f;
	}
	if (clientno == 7.0f)
	{
		return 128.0f;
	}
	if (clientno == 8.0f)
	{
		return 256.0f;
	}
	if (clientno == 9.0f)
	{
		return 512.0f;
	}
	if (clientno == 10.0f)
	{
		return 1024.0f;
	}
	if (clientno == 11.0f)
	{
		return 2048.0f;
	}
	if (clientno == 12.0f)
	{
		return 4096.0f;
	}
	if (clientno == 13.0f)
	{
		return 8192.0f;
	}
	if (clientno == 14.0f)
	{
		return 16384.0f;
	}
	if (clientno == 15.0f)
	{
		return 32768.0f;
	}
	return 0.0f;
}

// frikbot/bot.qc:885
float ClientNextAvailable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientNextAvailable);
	float clientno;
	clientno = G->max_clients;
s428544:
	frame.loop ();
	if (clientno > 0.0f)
	{
		clientno = clientno - 1.0f;
		F (OFS_RETURN) = qc::ClientBitFlag (clientno);
		if (QI ((float)((int)G->active_clients & (int)F (OFS_RETURN))))
			goto s428544;
		return clientno;
	}
	return -1.0f;
}

// frikbot/bot.qc:902
void DeveloperLightning (Ent e1, Ent e2, float flag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DeveloperLightning);
	qc::WriteByte (to::everyoneLossy (), 23.0f);
	if (flag != 0.0f)
	{
		qc::WriteByte (to::everyoneLossy (), 6.0f);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), 13.0f);
	}
	qc::WriteEntity (to::everyoneLossy (), e2);
	qc::WriteVec3 (to::everyoneLossy (), E (e1)->origin);
	qc::WriteVec3 (to::everyoneLossy (), E (e2)->origin);
}

// frikbot/bot.qc:925
float FindAnotherColor (float tcolor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindAnotherColor);
	float scolor = 0.0f;
	float bestbet = -1.0f;
	float bestp = 16.0f;
	while (frame.turn () && (scolor < 14.0f))
	{
		if (scolor != tcolor)
		{
			G->b_temp2 = G->player_head;
			float pcount = 0.0f;
			while (frame.turn () && (G->b_temp2 != G->world))
			{
				if (E (G->b_temp2)->team == (scolor + 1.0f))
				{
					pcount = pcount + 1.0f;
				}
				G->b_temp2 = E (G->b_temp2)->_next;
			}
			if ((pcount < bestp) && pcount)
			{
				bestbet = scolor;
				bestp = pcount;
			}
		}
		scolor = scolor + 1.0f;
	}
	if (bestbet < 0.0f)
	{
		bestbet = tcolor;
		while (frame.turn () && (bestbet == tcolor))
		{
			bestbet = qbi::floor (qbi::random () * 13.0f);
		}
	}
	return bestbet;
}

// frikbot/bot.qc:969
Ent GetClientEntity (float num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GetClientEntity);
	int upsy = G->world.ofs ();
	num = num + 1.0f;
	while (frame.turn () && (num > 0.0f))
	{
		num = num - 1.0f;
		upsy = bi::nextent (Ent (upsy)).ofs ();
	}
	return Ent (upsy);
}

// frikbot/bot.qc:982
void BotConnect (float whichteam, float whatbot, float whatskill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotConnect);
	float f = qc::ClientNextAvailable ();
	int uself = G->self.ofs ();
	if (f == -1.0f)
	{
		bi::bprint (qstr::unable_to_connect_a_bot_server);
		return;
	}
	G->bot_count = G->bot_count + 1.0f;
	G->self = qc::GetClientEntity (f);
	if (!QI (G->saved_bots))
	{
		qc::bot_start_topic (game::self (), 1.0f);
	}
	game::self ().set (&qfields::b_clientno, f);
	game::self ().set (&qfields::colormap, f + 1.0f);
	if (whatbot != 0.0f)
	{
		int t90 = qc::BotName (game::self (), whatbot).id ();
		game::self ().set (&qfields::netname, game::Str (t90));
	}
	else
	{
		int t91 = qc::PickARandomName (game::self ()).id ();
		game::self ().set (&qfields::netname, game::Str (t91));
	}
	whatskill = qbi::rint (whatskill);
	if (whatskill > 3.0f)
	{
		whatskill = 3.0f;
	}
	else if (whatskill < 0.0f)
	{
		whatskill = 0.0f;
	}
	game::self ().set (&qfields::b_skill, whatskill);
	if (G->teamplay && (!G->coop))
	{
		if (whichteam != 0.0f)
		{
			float t92 = qc::FindAnotherColor (E (uself)->team - 1.0f);
			game::self ().set (&qfields::b_pants, t92);
		}
		else
		{
			game::self ().set (&qfields::b_pants, E (uself)->team - 1.0f);
		}
		game::self ().set (&qfields::b_shirt, E (G->self)->b_pants);
	}
	game::self ().set (&qfields::team, E (G->self)->b_pants + 1.0f);
	qc::UpdateClient (G->self);
	qc::SetNewParms ();
	// QVR (MP bots phase 1): back on the next level of a coop game with what it had (as a player)
	bi::botcarryparms (G->self);
	game::self ().set (&qfields::ishuman, 2.0f);
	qc::ClientConnect ();
	qc::PutClientInServer ();
	float t93 = qc::ClientBitFlag (f);
	G->active_clients = (float)((int)G->active_clients | (int)t93);
	f = qc::ClientBitFlag (E (G->self)->b_num - 1.0f);
	G->current_bots = (float)((int)G->current_bots | (int)f);
	if (E (G->self)->b_num <= 8.0f)
	{
		G->saved_skills1 = (float)((int)(float)((int)G->saved_skills1 & (int)(65536.0f - (3.0f * f))) |
		                           (int)(E (G->self)->b_skill * f));
	}
	else
	{
		f = qc::ClientBitFlag (E (G->self)->b_num - 9.0f);
		G->saved_skills2 = (float)((int)(float)((int)G->saved_skills2 & (int)(65536.0f - (3.0f * f))) |
		                           (int)(E (G->self)->b_skill * f));
	}
	int h = bi::ftos (G->current_bots).id ();
	bi::cvar_set (qstr::scratch1, Str (h));
	h = bi::ftos (G->saved_skills1).id ();
	bi::cvar_set (qstr::scratch2, Str (h));
	h = bi::ftos (G->saved_skills2).id ();
	bi::cvar_set (qstr::scratch3, Str (h));
	G->self = Ent (uself);
}

// frikbot/bot.qc:1059
void BotDisconnect (Ent bot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotDisconnect);
	const SelfScope selfScope (bot);
	G->bot_count = G->bot_count - 1.0f;
	float t90 = qc::ClientBitFlag (E (G->self)->b_num - 1.0f);
	G->current_bots = G->current_bots - (float)((int)G->current_bots & (int)t90);
	int h = bi::ftos (G->current_bots).id ();
	bi::cvar_set (qstr::scratch1, Str (h));
	qc::ClientDisconnect (game::self ());
	if (E (G->self)->b_clientno != -1.0f)
	{
		game::self ().set (&qfields::frags, 0.0f);
		game::self ().set (&qfields::b_frags, 0.0f);
		game::self ().set (&qfields::netname, qstr::empty);
		game::self ().set (&qfields::classname, qstr::empty);
		game::self ().set (&qfields::health, 0.0f);
		qc::VR_ItemUtil_EntClearItems (G->self);
		game::self ().set (&qfields::armorvalue, 0.0f);
		game::self ().set (&qfields::weaponmodel, qstr::empty);
		game::self ().set (&qfields::b_pants, 0.0f);
		game::self ().set (&qfields::b_shirt, 0.0f);
		game::self ().set (&qfields::ammo_cells, 0.0f);
		game::self ().set (&qfields::ammo_rockets, 0.0f);
		game::self ().set (&qfields::ammo_nails, 0.0f);
		game::self ().set (&qfields::ammo_shells, 0.0f);
		qc::UpdateClient (G->self);
		float t91 = qc::ClientBitFlag (E (G->self)->b_clientno);
		G->active_clients = G->active_clients - (float)((int)G->active_clients & (int)t91);
		game::self ().set (&qfields::b_clientno, -1.0f);
	}
}

// frikbot/bot.qc:1104
void BotInvalidClientNo (float clientno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotInvalidClientNo);
	const Ent self = game::self ();
	int bot = qc::GetClientEntity (clientno).ofs ();
	if (E (bot)->b_clientno > 0.0f)
	{
		float t90 = qc::ClientBitFlag (self->b_clientno);
		if ((float)((int)G->active_clients & (int)t90) != 0.0f)
		{
			Ent (bot).set (&qfields::b_clientno, -1.0f);
			qc::BotDisconnect (Ent (bot));
			float t91 = qc::ClientBitFlag (self->b_clientno);
			G->active_clients = (float)((int)G->active_clients | (int)t91);
			qc::BotConnect (0.0f, E (bot)->b_num, E (bot)->b_skill);
			return;
		}
	}
}

// frikbot/bot.qc:1129
void LoadWaypoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LoadWaypoint);
	glm::vec3 org;
	org.x = qbi::cvar_hget (G->cvarh_saved1);
	org.y = qbi::cvar_hget (G->cvarh_saved2);
	org.z = qbi::cvar_hget (G->cvarh_saved3);
	int tep = qc::make_waypoint (org).ofs ();
	float r = qbi::cvar_hget (G->cvarh_saved4);
	Ent (tep).set (&qfields::b_aiflags, qbi::floor (r / 4.0f));
	Ent (tep).set (&qfields::b_pants, qbi::cvar_hget (G->cvarh_scratch1));
	Ent (tep).set (&qfields::b_skill, qbi::cvar_hget (G->cvarh_scratch2));
	Ent (tep).set (&qfields::b_shirt, qbi::cvar_hget (G->cvarh_scratch3));
	Ent (tep).set (&qfields::b_frags, qbi::cvar_hget (G->cvarh_scratch4));
}

// frikbot/bot.qc:1149
void bot_return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_return);
	if (G->time > 2.0f)
	{
		if ((G->waypoint_mode == qk::WM_DYNAMIC) || (G->waypoint_mode == qk::WM_LOADED))
		{
			if ((float)((int)G->saved_bots & (int)1.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 1.0f, (float)((int)G->saved_skills1 & (int)3.0f));
			}
			if ((float)((int)G->saved_bots & (int)2.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 2.0f, (float)((int)G->saved_skills1 & (int)12.0f) / 4.0f);
			}
			if ((float)((int)G->saved_bots & (int)4.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 3.0f, (float)((int)G->saved_skills1 & (int)48.0f) / 16.0f);
			}
			if ((float)((int)G->saved_bots & (int)8.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 4.0f, (float)((int)G->saved_skills1 & (int)192.0f) / 64.0f);
			}
			if ((float)((int)G->saved_bots & (int)16.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 5.0f, (float)((int)G->saved_skills1 & (int)768.0f) / 256.0f);
			}
			if ((float)((int)G->saved_bots & (int)32.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 6.0f, (float)((int)G->saved_skills1 & (int)3072.0f) / 1024.0f);
			}
			if ((float)((int)G->saved_bots & (int)64.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 7.0f, (float)((int)G->saved_skills1 & (int)12288.0f) / 4096.0f);
			}
			if ((float)((int)G->saved_bots & (int)128.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 8.0f, (float)((int)G->saved_skills1 & (int)49152.0f) / 16384.0f);
			}
			if ((float)((int)G->saved_bots & (int)256.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 9.0f, (float)((int)G->saved_skills2 & (int)3.0f));
			}
			if ((float)((int)G->saved_bots & (int)512.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 10.0f, (float)((int)G->saved_skills2 & (int)12.0f) / 4.0f);
			}
			if ((float)((int)G->saved_bots & (int)1024.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 11.0f, (float)((int)G->saved_skills2 & (int)48.0f) / 16.0f);
			}
			if ((float)((int)G->saved_bots & (int)2048.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 12.0f, (float)((int)G->saved_skills2 & (int)192.0f) / 64.0f);
			}
			if ((float)((int)G->saved_bots & (int)4096.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 13.0f, (float)((int)G->saved_skills2 & (int)768.0f) / 256.0f);
			}
			if ((float)((int)G->saved_bots & (int)8192.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 14.0f, (float)((int)G->saved_skills2 & (int)3072.0f) / 1024.0f);
			}
			if ((float)((int)G->saved_bots & (int)16384.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 15.0f, (float)((int)G->saved_skills2 & (int)12288.0f) / 4096.0f);
			}
			if ((float)((int)G->saved_bots & (int)32768.0f) != 0.0f)
			{
				qc::BotConnect (0.0f, 16.0f, (float)((int)G->saved_skills2 & (int)49152.0f) / 16384.0f);
			}
			G->saved_bots = 0.0f;
		}
	}
}

// frikbot/bot.qc:1179
void WaypointWatch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaypointWatch);
	if (G->framecount < 4.0f)
	{
		return;
	}
	if (G->max_clients < 2.0f)
	{
		return;
	}
	if (G->waypoint_mode != qk::WM_UNINIT)
	{
		float bigboobs = qbi::cvar_hget (G->cvarh_saved4);
		if (!(bigboobs != 0.0f))
		{
			return;
		}
		if ((float)((int)bigboobs & (int)3.0f) == 1.0f)
		{
			qc::ClearAllWays ();
		}
		else if ((float)((int)bigboobs & (int)3.0f) == 3.0f)
		{
			qc::FixWaypoints ();
			int h = bi::ftos (G->b_options).id ();
			bi::cvar_set (qstr::saved1, Str (h));
			bi::cvar_set (qstr::saved4, qstr::n0);
			bi::cvar_set (qstr::scratch1, qstr::n0);
			G->waypoint_mode = qk::WM_LOADED;
			return;
		}
		qc::LoadWaypoint ();
		G->waypoint_mode = qk::WM_LOADING;
		bi::cvar_set (qstr::saved4, qstr::n0);
		return;
	}
	G->b_options = qbi::cvar_hget (G->cvarh_saved1);
	if (G->coop || (float)((int)G->b_options & (int)qk::OPT_SAVEBOTS))
	{
		G->saved_bots = qbi::cvar_hget (G->cvarh_scratch1);
		G->saved_skills1 = qbi::cvar_hget (G->cvarh_scratch2);
		G->saved_skills2 = qbi::cvar_hget (G->cvarh_scratch3);
	}
	bi::cvar_set (qstr::saved4, qstr::n0);
	if (G->max_clients > 1.0f)
	{
		bi::localcmd (qstr::exec_maps);
		bi::localcmd (G->mapname);
		bi::localcmd (qstr::way_nl);
		G->waypoint_mode = qk::WM_DYNAMIC;
		qc::bot_map_load ();
		return;
	}
	G->waypoint_mode = qk::WM_LOADED;
}

// frikbot/bot.qc:1233
void BotFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotFrame);
	G->sv_maxspeed = qbi::cvar_hget (G->cvarh_sv_maxspeed);
	G->sv_gravity = qbi::cvar_hget (G->cvarh_sv_gravity);
	G->sv_friction = qbi::cvar_hget (G->cvarh_sv_friction);
	G->sv_accelerate = qbi::cvar_hget (G->cvarh_sv_accelerate);
	G->sv_stopspeed = qbi::cvar_hget (G->cvarh_sv_stopspeed);
	// in NQ this is alright
	G->real_frametime = G->frametime;
	G->self = Ent (bi::nextent (G->world).ofs ());
	float num = 0.0f;
	while (frame.turn () && (num < G->max_clients))
	{
		if (E (G->self)->ishuman == 0.0f)
		{
			float t90 = qc::ClientBitFlag (num);
			if ((float)((int)G->active_clients & (int)t90) != 0.0f)
			{
				qc::frik_obstacles (game::self ());
				if ((float)((int)E (E (G->self)->vr_botreach)->flags & (int)qk::FL_CLIENT) != 0.0f)
				{
					// QVR: its hand on a player's weapon: it stands to take hold (MP B11 part 4)
					game::self ().set (&qfields::keys, 0.0f);
				}
				qc::CL_KeyMove (game::self ());
				qc::bot_setvrfields ();
				// QVR: its stick as a player's move (vr_pmove.cpp)
				G->bot_pmove = bi::botmovethink (E (G->self)->movevect);
				qc::SV_ClientThink (game::self ());
				qc::SV_Physics_Client ();
			}
		}
		G->self = Ent (bi::nextent (G->self).ofs ());
		num = num + 1.0f;
	}
	qc::WaypointWatch ();
	if (G->saved_bots != 0.0f)
	{
		qc::bot_return ();
	}
}

// frikbot/bot.qc:1285
void BotImpulses ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotImpulses);
	float f;
	switch (qcpp_case (E (G->self)->impulse))
	{
		case 100:
			f = qbi::cvar_hget (G->cvarh_skill);
			qc::BotConnect (0.0f, 0.0f, f);
			break;
		case 101:
			f = qbi::cvar_hget (G->cvarh_skill);
			qc::BotConnect (1.0f, 0.0f, f);
			break;
		case 102:
			qc::KickABot ();
			break;
		case 103:
			qc::botcam_u ();
			break;
		case 104:
			qc::bot_way_edit ();
			break;
		default:
			return;
			break;
	}
	game::self ().set (&qfields::impulse, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
