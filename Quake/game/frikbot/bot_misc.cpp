// bot_misc.cpp -- the game code of QuakeC's frikbot/bot_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/frikbot.h"
#include "gview/frikbot/bot_misc.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int netname = 74;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int BotName = 9566;
constexpr int PickARandomName = 9567;
constexpr int bot_start_topic = 9568;
constexpr int bot_chat = 9569;
constexpr int KickABot = 9570;
constexpr int realorigin = 9571;
constexpr int fisible = 9572;
constexpr int wisible = 9573;
constexpr int sisible = 9574;
constexpr int angcomp = 9575;
constexpr int fov = 9576;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// frikbot/bot_misc.qc:54
Str BotName (Ent self, float r)
{
	QCPP_FN (BotName);
	self.set (&qfields::b_num, r);
	if (r == 1.0f)
	{
		self.set (&qfields::b_pants, 11.0f);
		self.set (&qfields::b_shirt, 0.0f);
		return QS ("Vincent");
	}
	if (r == 2.0f)
	{
		self.set (&qfields::b_pants, 1.0f);
		self.set (&qfields::b_shirt, 3.0f);
		return QS ("Bishop");
	}
	if (r == 3.0f)
	{
		self.set (&qfields::b_pants, 13.0f);
		self.set (&qfields::b_shirt, 2.0f);
		return QS ("Nomad");
	}
	if (r == 4.0f)
	{
		self.set (&qfields::b_pants, 7.0f);
		self.set (&qfields::b_shirt, 6.0f);
		return QS ("Hudson");
	}
	if (r == 5.0f)
	{
		self.set (&qfields::b_pants, 12.0f);
		self.set (&qfields::b_shirt, 6.0f);
		return QS ("Lore");
	}
	if (r == 6.0f)
	{
		self.set (&qfields::b_pants, 4.0f);
		self.set (&qfields::b_shirt, 4.0f);
		return QS ("Servo");
	}
	if (r == 7.0f)
	{
		self.set (&qfields::b_pants, 2.0f);
		self.set (&qfields::b_shirt, 5.0f);
		return QS ("Gort");
	}
	if (r == 8.0f)
	{
		self.set (&qfields::b_pants, 10.0f);
		self.set (&qfields::b_shirt, 3.0f);
		return QS ("Kryten");
	}
	if (r == 9.0f)
	{
		self.set (&qfields::b_pants, 9.0f);
		self.set (&qfields::b_shirt, 4.0f);
		return QS ("Pimp Bot");
	}
	if (r == 10.0f)
	{
		self.set (&qfields::b_pants, 4.0f);
		self.set (&qfields::b_shirt, 7.0f);
		return QS ("Max");
	}
	if (r == 11.0f)
	{
		self.set (&qfields::b_pants, 3.0f);
		self.set (&qfields::b_shirt, 11.0f);
		return QS ("Marvin");
	}
	if (r == 12.0f)
	{
		self.set (&qfields::b_pants, 13.0f);
		self.set (&qfields::b_shirt, 12.0f);
		return QS ("Erwin");
	}
	if (r == 13.0f)
	{
		self.set (&qfields::b_pants, 11.0f);
		self.set (&qfields::b_shirt, 2.0f);
		return QS ("FrikBot");
	}
	if (r == 14.0f)
	{
		self.set (&qfields::b_pants, 0.0f);
		self.set (&qfields::b_shirt, 2.0f);
		return QS ("Krosis");
	}
	if (r == 15.0f)
	{
		self.set (&qfields::b_pants, 8.0f);
		self.set (&qfields::b_shirt, 9.0f);
		return QS ("Gypsy");
	}
	self.set (&qfields::b_pants, 5.0f);
	self.set (&qfields::b_shirt, 10.0f);
	return QS ("Hal");
}

// frikbot/bot_misc.qc:154
Str PickARandomName (Ent self)
{
	QCPP_FN (PickARandomName);
	if (G->bot_count > 16.0f)
	{
		return QS ("player");
	}
	int h = QS ("Random").id ();
	float y = 1.0f;
	while (frame.turn () && (y != 0.0f))
	{
		float test = qbi::ceil (qbi::random () * 16.0f);
		h = qc::BotName (self, test).id ();
		int t = bi::find (G->world, fld::netname, Str (h)).ofs ();
		if (!(t == G->world.ofs ()))
			continue;
		y = 0.0f;
	}
	return Str (h);
}

// frikbot/bot_misc.qc:200
void bot_start_topic (Ent self, float tpic)
{
	QCPP_FN (bot_start_topic);
	if (qbi::random () < 0.200000003f)
	{
		G->b_topic = tpic;
		G->b_originator = self;
		return;
	}
	G->b_topic = 0.0f;
}

// frikbot/bot_misc.qc:211
void bot_chat (Ent self)
{
	QCPP_FN (bot_chat);
	if ((float)((int)G->b_options & (int)qk::OPT_NOCHAT) != 0.0f)
	{
		return;
	}
	float r = qbi::ceil (qbi::random () * 6.0f);
	if (self->b_chattime > G->time)
	{
		if (self->b_skill < 2.0f)
		{
			self.set (&qfields::button2, 0.0f);
			self.set (&qfields::button0, 0.0f);
			self.set (&qfields::keys, 0.0f);
		}
		return;
	}
	if (self->b_chattime != 0.0f)
	{
		switch (qcpp_case (G->b_topic))
		{
			case 1:
				if (G->b_originator == self)
				{
					switch (qcpp_case (r))
					{
						case 1:
							qc::BotSay (self, QS (": lo all\n"));
							qc::bot_start_topic (self, 8.0f);
							break;
						case 2:
							qc::BotSay (self, QS (": hey everyone\n"));
							qc::bot_start_topic (self, 8.0f);
							break;
						case 3:
							qc::BotSay (self, QS (": prepare to be fragged!\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 4:
							qc::BotSay (self, QS (": boy this is laggy\n"));
							qc::bot_start_topic (self, 11.0f);
							break;
						case 5:
							qc::BotSay (self, QS (": #mm getting some lag here\n"));
							qc::bot_start_topic (self, 11.0f);
							break;
						default:
							qc::BotSay (self, QS (": hi everyone\n"));
							qc::bot_start_topic (self, 8.0f);
							break;
					}
				}
				break;
			case 2:
				if (G->b_originator == self)
				{
					switch (qcpp_case (r))
					{
						case 1:
							qc::BotSay (self, QS (": take that\n"));
							break;
						case 2:
							qc::BotSay (self, QS (": yehaww!\n"));
							break;
						case 3:
							qc::BotSay (self, QS (": wh00p\n"));
							break;
						case 4:
							qc::BotSay (self, QS (": j00_sawk();\n"));
							break;
						case 5:
							qc::BotSay (self, QS (": i rule\n"));
							break;
						default:
							qc::BotSay (self, QS (": eat that\n"));
							break;
					}
					qc::bot_start_topic (self, 0.0f);
				}
				break;
			case 3:
				if (G->b_originator == self)
				{
					if (r < 3.0f)
					{
						qc::BotSayTeam (self, QS (": friendly eyes\n"));
					}
					else
					{
						qc::BotSayTeam (self, QS (": team eyes\n"));
					}
					qc::bot_start_topic (self, 0.0f);
				}
				break;
			case 4:
				if (G->b_originator == self)
				{
					if (r < 3.0f)
					{
						qc::BotSayTeam (self, QS (": on your back\n"));
					}
					else
					{
						qc::BotSayTeam (self, QS (": I'm with you\n"));
					}
					qc::bot_start_topic (self, 0.0f);
				}
				break;
			case 5:
				if (G->b_originator == self)
				{
					if (r < 3.0f)
					{
						qc::BotSayTeam (self, QS (": I need help\n"));
					}
					else
					{
						qc::BotSayTeam (self, QS (": need backup\n"));
					}
					qc::bot_start_topic (self, 0.0f);
				}
				break;
			case 6:
				if (G->b_originator == self)
				{
					switch (qcpp_case (r))
					{
						case 1:
							qc::BotSay (self, QS (": sun got in my eyes\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 2:
							qc::BotSay (self, QS (": mouse needs cleaning\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 3:
							qc::BotSay (self, QS (": i meant to do that\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 4:
							qc::BotSay (self, QS (": lag\n"));
							qc::bot_start_topic (self, 11.0f);
							break;
						case 5:
							qc::BotSay (self, QS (": killer lag\n"));
							qc::bot_start_topic (self, 11.0f);
							break;
						default:
							qc::BotSay (self, QS (": 100% lag\n"));
							qc::bot_start_topic (self, 11.0f);
							break;
					}
				}
				break;
			case 7:
				switch (qcpp_case (r))
				{
					case 1:
						qc::BotSay (self, QS (": gg\n"));
						break;
					case 2:
						qc::BotSay (self, QS (": gg all\n"));
						break;
					case 3:
						qc::BotSay (self, QS (": that was fun\n"));
						break;
					case 4:
						qc::BotSay (self, QS (": good game\n"));
						break;
					case 5:
						qc::BotSay (self, QS (": pah\n"));
						break;
					default:
						qc::BotSay (self, QS (": hrm\n"));
						break;
				}
				qc::bot_start_topic (self, 0.0f);
				break;
			case 8:
				if (G->b_originator != self)
				{
					switch (qcpp_case (r))
					{
						case 1:
							qc::BotSay (self, QS (": heya\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 2:
							qc::BotSay (self, QS (": welcome\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 3:
							qc::BotSayInit (self);
							qc::BotSay2 (QS (": hi "));
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (QS ("\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 4:
							qc::BotSayInit (self);
							qc::BotSay2 (QS (": hey "));
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (QS ("\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 5:
							qc::BotSay (self, QS (": howdy\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						default:
							qc::BotSay (self, QS (": lo\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
					}
				}
				break;
			case 9:
				if (G->b_originator != self)
				{
					switch (qcpp_case (r))
					{
						case 1:
							qc::BotSay (self, QS (": hah\n"));
							break;
						case 2:
							qc::BotSay (self, QS (": heheh\n"));
							break;
						case 3:
							qc::BotSayInit (self);
							qc::BotSay2 (QS (": good work "));
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (QS ("\n"));
							break;
						case 4:
							qc::BotSayInit (self);
							qc::BotSay2 (QS (": nice1 "));
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (QS ("\n"));
							break;
						case 5:
							qc::BotSay (self, QS (": lol\n"));
							break;
						default:
							qc::BotSay (self, QS (": :)\n"));
							break;
					}
					G->b_topic = 6.0f;
				}
				break;
			case 10:
				if (G->b_originator != self)
				{
					switch (qcpp_case (r))
					{
						case 1:
							qc::BotSay (self, QS (": have a nice dip?\n"));
							break;
						case 2:
							qc::BotSay (self, QS (": bah I hate levels with lava\n"));
							break;
						case 3:
							qc::BotSayInit (self);
							qc::BotSay2 (QS (": good job "));
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (QS ("\n"));
							break;
						case 4:
							qc::BotSayInit (self);
							qc::BotSay2 (QS (": nice backflip "));
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (QS ("\n"));
							break;
						case 5:
							qc::BotSay (self, QS (": watch your step\n"));
							break;
						default:
							qc::BotSay (self, QS (": hehe\n"));
							break;
					}
					G->b_topic = 6.0f;
				}
				break;
			case 11:
				if (G->b_originator != self)
				{
					switch (qcpp_case (r))
					{
						case 1:
							qc::BotSayInit (self);
							qc::BotSay2 (QS (": yeah right "));
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (QS ("\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 2:
							qc::BotSay (self, QS (": ping\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 3:
							qc::BotSay (self, QS (": shuddup, you're an lpb\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 4:
							qc::BotSay (self, QS (": lag my eye\n"));
							qc::bot_start_topic (self, 0.0f);
							break;
						case 5:
							qc::BotSay (self, QS (": yeah\n"));
							qc::bot_start_topic (self, 11.0f);
							break;
						default:
							qc::BotSay (self, QS (": totally\n"));
							qc::bot_start_topic (self, 11.0f);
							break;
					}
				}
				break;
		}
		self.set (&qfields::b_chattime, 0.0f);
		return;
	}
	if (G->b_topic != 0.0f)
	{
		if (qbi::random () < 0.5f)
		{
			if (self == G->b_originator)
			{
				if (!(G->b_topic <= 7.0f))
				{
					return;
				}
				self.set (&qfields::b_chattime, G->time + 2.0f);
				return;
			}
			if (G->b_topic >= 7.0f)
			{
				self.set (&qfields::b_chattime, G->time + 2.0f);
			}
		}
	}
}

// frikbot/bot_misc.qc:535
void KickABot ()
{
	QCPP_FN (KickABot);
	int ty = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && (ty != G->world.ofs ()))
	{
		if (!QI (E (ty)->ishuman))
		{
			qc::BotDisconnect (Ent (ty));
			Ent (ty).set (&qfields::ishuman, 1.0f);
			ty = G->world.ofs ();
			continue;
		}
		ty = bi::find (Ent (ty), fld::classname, QS ("player")).ofs ();
	}
}

// frikbot/bot_misc.qc:565
glm::vec3 realorigin (Ent ent)
{
	const FnFrame frame (fnum::realorigin);
	return (E (ent)->absmin + E (ent)->absmax) * 0.5f;
}

// frikbot/bot_misc.qc:582
float fisible (Ent self, Ent targ)
{
	QCPP_FN (fisible);
	float thruwater, pc1, pc2;
	glm::vec3 org, spot1;
	org = qc::realorigin (targ);
	spot1 = self->origin + self->view_ofs;
	if (E (targ)->solid == qk::SOLID_BSP)
	{
		bi::traceline (spot1, org, 1.0f, self);
		if (G->trace_ent == targ)
		{
			return 1.0f;
		}
		if (G->trace_fraction == 1.0f)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	pc1 = bi::pointcontents (org);
	pc2 = bi::pointcontents (spot1);
	if (QCPP_SEQ (E (targ)->classname, QS ("player")))
	{
		thruwater = 0.0f;
	}
	else
	{
		if (pc1 == qk::CONTENT_LAVA)
		{
			return 0.0f;
		}
		thruwater = 1.0f;
		// targ's origin is in water or other liquid
	}
	if (pc1 < -1.0f)
	{
		if (!(pc2 != pc1))
			goto s434759;
		bi::traceline (spot1, org + E (targ)->mins, 1.0f, self);
		if (G->trace_inopen != 0.0f)
		{
			if (G->trace_inwater != 0.0f)
			{
				if (!QI (thruwater))
				{
					return 0.0f;
				}
			}
		}
		if (G->trace_ent == targ)
		{
			return 1.0f;
		}
		if (G->trace_fraction == 1.0f)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	if (pc2 != pc1)
	{
		bi::traceline (spot1, org + E (targ)->maxs, 1.0f, self);
		if (G->trace_inopen != 0.0f)
		{
			if (G->trace_inwater != 0.0f)
			{
				if (!QI (thruwater))
				{
					return 0.0f;
				}
			}
		}
		if (G->trace_ent == targ)
		{
			return 1.0f;
		}
		if (G->trace_fraction == 1.0f)
		{
			return 1.0f;
		}
		return 0.0f;
	}
s434759:
	bi::traceline (spot1, org, 1.0f, self);
	if (G->trace_ent == targ)
	{
		return 1.0f;
	}
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (spot1, org + E (targ)->maxs, 1.0f, self);
	if (G->trace_ent == targ)
	{
		return 1.0f;
	}
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (spot1, org + E (targ)->mins, 1.0f, self);
	if (G->trace_ent == targ)
	{
		return 1.0f;
	}
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// frikbot/bot_misc.qc:677
float wisible (Ent self, Ent targ1, Ent targ2)
{
	QCPP_FN (wisible);
	int ignore;
	glm::vec3 spot1, spot2;
	spot1 = E (targ1)->origin;
	spot2 = qc::realorigin (targ2);
	ignore = self.ofs ();
	do
	{
		frame.loop ();
		bi::traceline (spot1, spot2, 1.0f, Ent (ignore));
		spot1 = qc::realorigin (G->trace_ent);
		ignore = G->trace_ent.ofs ();
	} while ((G->trace_ent != G->world) && (G->trace_fraction != 1.0f));
	if (qveq (G->trace_endpos, spot2))
	{
		return 1.0f;
	}
	return 0.0f;
}

// frikbot/bot_misc.qc:710
float sisible (Ent self, Ent targ)
{
	QCPP_FN (sisible);
	bi::traceline (self->origin, E (targ)->origin, 1.0f, self);
	if (G->trace_ent == targ)
	{
		return 1.0f;
	}
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// frikbot/bot_misc.qc:731
float angcomp (float y1, float y2)
{
	QCPP_FN (angcomp);
	y1 = bi::anglemod (y1);
	y2 = bi::anglemod (y2);
	float answer = y1 - y2;
	if (answer > 180.0f)
	{
		answer = answer - 360.0f;
		return answer;
	}
	if (answer < -180.0f)
	{
		answer = answer + 360.0f;
	}
	return answer;
}

// frikbot/bot_misc.qc:754
float fov (Ent self, Ent targ)
{
	QCPP_FN (fov);
	glm::vec3 yawn = qc::realorigin (targ);
	yawn = (yawn + E (targ)->view_ofs) - (self->origin + self->view_ofs);
	yawn = qbi::normalize (yawn);
	yawn = bi::vectoangles (yawn);
	float g_ = qc::angcomp (self->v_angle.x, yawn.x);
	if (qbi::fabs (g_) > 45.0f)
	{
		return 0.0f;
	}
	g_ = qc::angcomp (self->v_angle.y, yawn.y);
	if (qbi::fabs (g_) > 60.0f)
	{
		return 0.0f;
	}
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
