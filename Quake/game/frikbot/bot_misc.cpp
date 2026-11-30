// bot_misc.cpp -- the game code of QuakeC's frikbot/bot_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "gview/frikbot/bot_misc.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int netname = 74;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int traceline = 15;
constexpr int pointcontents = 36;
constexpr int anglemod = 283;
constexpr int vectoangles = 44;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// frikbot/bot_misc.qc:54
int BotName (float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotName, 4);
	const Ent self = game::self ();
	// self.b_num = r;
	self.set (&qfields::b_num, r);
	// if(r == 1)
	if (r == 1.0f)
	{
		// self.b_pants = 11;
		self.set (&qfields::b_pants, 11.0f);
		// self.b_shirt = 0;
		self.set (&qfields::b_shirt, 0.0f);
		// return "Vincent";
		return QSTR(64045, "Vincent");
	}
	// else if(r == 2)
	if (r == 2.0f)
	{
		// self.b_pants = 1;
		self.set (&qfields::b_pants, 1.0f);
		// self.b_shirt = 3;
		self.set (&qfields::b_shirt, 3.0f);
		// return "Bishop";
		return QSTR(64046, "Bishop");
	}
	// else if(r == 3)
	if (r == 3.0f)
	{
		// self.b_pants = 13;
		self.set (&qfields::b_pants, 13.0f);
		// self.b_shirt = 2;
		self.set (&qfields::b_shirt, 2.0f);
		// return "Nomad";
		return QSTR(64047, "Nomad");
	}
	// else if(r == 4)
	if (r == 4.0f)
	{
		// self.b_pants = 7;
		self.set (&qfields::b_pants, 7.0f);
		// self.b_shirt = 6;
		self.set (&qfields::b_shirt, 6.0f);
		// return "Hudson";
		return QSTR(64048, "Hudson");
	}
	// else if(r == 5)
	if (r == 5.0f)
	{
		// self.b_pants = 12;
		self.set (&qfields::b_pants, 12.0f);
		// self.b_shirt = 6;
		self.set (&qfields::b_shirt, 6.0f);
		// return "Lore";
		return QSTR(64049, "Lore");
	}
	// else if(r == 6)
	if (r == 6.0f)
	{
		// self.b_pants = 4;
		self.set (&qfields::b_pants, 4.0f);
		// self.b_shirt = 4;
		self.set (&qfields::b_shirt, 4.0f);
		// return "Servo";
		return QSTR(64050, "Servo");
	}
	// else if(r == 7)
	if (r == 7.0f)
	{
		// self.b_pants = 2;
		self.set (&qfields::b_pants, 2.0f);
		// self.b_shirt = 5;
		self.set (&qfields::b_shirt, 5.0f);
		// return "Gort";
		return QSTR(64051, "Gort");
	}
	// else if(r == 8)
	if (r == 8.0f)
	{
		// self.b_pants = 10;
		self.set (&qfields::b_pants, 10.0f);
		// self.b_shirt = 3;
		self.set (&qfields::b_shirt, 3.0f);
		// return "Kryten";
		return QSTR(64052, "Kryten");
	}
	// else if(r == 9)
	if (r == 9.0f)
	{
		// self.b_pants = 9;
		self.set (&qfields::b_pants, 9.0f);
		// self.b_shirt = 4;
		self.set (&qfields::b_shirt, 4.0f);
		// return "Pimp Bot";
		return QSTR(64053, "Pimp Bot");
	}
	// else if(r == 10)
	if (r == 10.0f)
	{
		// self.b_pants = 4;
		self.set (&qfields::b_pants, 4.0f);
		// self.b_shirt = 7;
		self.set (&qfields::b_shirt, 7.0f);
		// return "Max";
		return QSTR(64054, "Max");
	}
	// else if(r == 11)
	if (r == 11.0f)
	{
		// self.b_pants = 3;
		self.set (&qfields::b_pants, 3.0f);
		// self.b_shirt = 11;
		self.set (&qfields::b_shirt, 11.0f);
		// return "Marvin";
		return QSTR(64055, "Marvin");
	}
	// else if(r == 12)
	if (r == 12.0f)
	{
		// self.b_pants = 13;
		self.set (&qfields::b_pants, 13.0f);
		// self.b_shirt = 12;
		self.set (&qfields::b_shirt, 12.0f);
		// return "Erwin";
		return QSTR(64056, "Erwin");
	}
	// else if(r == 13)
	if (r == 13.0f)
	{
		// self.b_pants = 11;
		self.set (&qfields::b_pants, 11.0f);
		// self.b_shirt = 2;
		self.set (&qfields::b_shirt, 2.0f);
		// return "FrikBot";
		return QSTR(64057, "FrikBot");
	}
	// else if(r == 14)
	if (r == 14.0f)
	{
		// self.b_pants = 0;
		self.set (&qfields::b_pants, 0.0f);
		// self.b_shirt = 2;
		self.set (&qfields::b_shirt, 2.0f);
		// return "Krosis";
		return QSTR(64058, "Krosis");
	}
	// else if(r == 15)
	if (r == 15.0f)
	{
		// self.b_pants = 8;
		self.set (&qfields::b_pants, 8.0f);
		// self.b_shirt = 9;
		self.set (&qfields::b_shirt, 9.0f);
		// return "Gypsy";
		return QSTR(64059, "Gypsy");
	}
	// self.b_pants = 5;
	self.set (&qfields::b_pants, 5.0f);
	// self.b_shirt = 10;
	self.set (&qfields::b_shirt, 10.0f);
	// return "Hal";
	return QSTR(64060, "Hal");
}

// frikbot/bot_misc.qc:154
int PickARandomName ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PickARandomName, 2);
	float y, test;
	int h, t;
	// if(bot_count > 16)
	if (G->bot_count > 16.0f)
	{
		// return "player";
		return QSTR(53483, "player");
	}
	// string h = "Random";
	h = QSTR(64061, "Random");
	// y = TRUE;
	y = G->TRUE_;
	// while(y)
	for (;;)
	{
		frame.loop (2);
		if (!(y != 0.0f)) break;
		// test = ceil(random() * 16);
		test = qbi::ceil(qbi::random() * 16.0f);
		// h = BotName(test);
		h = qc::BotName(test);
		// t = find(world, netname, h);
		t = QBUILTINI(qb::find, G->world, fld::netname, h);
		// if(t == world)
		if (!(t == G->world.ofs ())) continue;
		// y = FALSE;
		y = G->cVR_OffHand;
	}
	// }
	// return h;
	return h;
}

// frikbot/bot_misc.qc:200
void bot_start_topic (float tpic)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_start_topic, 1);
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// b_topic = tpic;
		G->b_topic = tpic;
		// b_originator = self;
		G->b_originator = G->self;
		// };
		return;
	}
	// b_topic = 0;
	G->b_topic = 0.0f;
	// };
}

// frikbot/bot_misc.qc:211
void bot_chat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_chat, 3);
	const Ent self = game::self ();
	float r, t0;
	// if(b_options & OPT_NOCHAT)
	if ((float)((int)G->b_options & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return;
		return;
	}
	// r = ceil (random() * 6);
	r = qbi::ceil(qbi::random() * 6.0f);
	// if(self.b_chattime > time)
	if (self->b_chattime > G->time)
	{
		// if(self.b_skill < 2)
		if (self->b_skill < 2.0f)
		{
			// self.keys = self.button0 = self.button2 = 0;
			self.set (&qfields::button2, 0.0f);
			self.set (&qfields::button0, 0.0f);
			self.set (&qfields::keys, 0.0f);
		}
		// return;
		return;
	}
	// else if(self.b_chattime)
	if (self->b_chattime != 0.0f)
	{
		// if(b_topic == 1)
		switch (qcpp_case(G->b_topic))
		{
		case 1:
			// if(b_originator == self)
			if (G->b_originator == G->self)
			{
				// if(r == 1)
				if (r == 1.0f)
				{
					// BotSay(": lo all\n");
					qc::BotSay(QSTR(64062, ": lo all\n"));
					// bot_start_topic(8);
					qc::bot_start_topic(8.0f);
					// else if(r == 2)
				}
				else if (r == 2.0f)
				{
					// BotSay(": hey everyone\n");
					qc::BotSay(QSTR(64063, ": hey everyone\n"));
					// bot_start_topic(8);
					qc::bot_start_topic(8.0f);
					// else if(r == 3)
				}
				else if (r == 3.0f)
				{
					// BotSay(": prepare to be fragged!\n");
					qc::BotSay(QSTR(64064, ": prepare to be fragged!\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 4)
				}
				else if (r == 4.0f)
				{
					// BotSay(": boy this is laggy\n");
					qc::BotSay(QSTR(64065, ": boy this is laggy\n"));
					// bot_start_topic(11);
					qc::bot_start_topic(11.0f);
					// else if(r == 5)
				}
				else if (r == 5.0f)
				{
					// BotSay(": #mm getting some lag here\n");
					qc::BotSay(QSTR(64066, ": #mm getting some lag here\n"));
					// bot_start_topic(11);
					qc::bot_start_topic(11.0f);
					// else
					// BotSay(": hi everyone\n");
				}
				else
				{
					qc::BotSay(QSTR(64067, ": hi everyone\n"));
					// bot_start_topic(8);
					qc::bot_start_topic(8.0f);
					// else if(b_topic == 2)
				}
			}
			break;
		case 2:
			// if(b_originator == self)
			if (G->b_originator == G->self)
			{
				// if(r == 1)
				if (r == 1.0f)
				{
					// BotSay(": take that\n");
					qc::BotSay(QSTR(64068, ": take that\n"));
					// else if(r == 2)
				}
				else if (r == 2.0f)
				{
					// BotSay(": yehaww!\n");
					qc::BotSay(QSTR(64069, ": yehaww!\n"));
					// else if(r == 3)
				}
				else if (r == 3.0f)
				{
					// BotSay(": wh00p\n");
					qc::BotSay(QSTR(64070, ": wh00p\n"));
					// else if(r == 4)
				}
				else if (r == 4.0f)
				{
					// BotSay(": j00_sawk();\n");
					qc::BotSay(QSTR(64071, ": j00_sawk();\n"));
					// else if(r == 5)
				}
				else if (r == 5.0f)
				{
					// BotSay(": i rule\n");
					qc::BotSay(QSTR(64072, ": i rule\n"));
					// else
					// BotSay(": eat that\n");
				}
				else
				{
					qc::BotSay(QSTR(64073, ": eat that\n"));
					// bot_start_topic(0);
				}
				qc::bot_start_topic(0.0f);
			}
			// else if(b_topic == 3)
			break;
		case 3:
			// if(b_originator == self)
			if (G->b_originator == G->self)
			{
				// if(r < 3)
				if (r < 3.0f)
				{
					// BotSayTeam(": friendly eyes\n");
					qc::BotSayTeam(QSTR(64074, ": friendly eyes\n"));
					// else
					// BotSayTeam(": team eyes\n");
				}
				else
				{
					qc::BotSayTeam(QSTR(64075, ": team eyes\n"));
					// bot_start_topic(0);
				}
				qc::bot_start_topic(0.0f);
			}
			// else if(b_topic == 4)
			break;
		case 4:
			// if(b_originator == self)
			if (G->b_originator == G->self)
			{
				// if(r < 3)
				if (r < 3.0f)
				{
					// BotSayTeam(": on your back\n");
					qc::BotSayTeam(QSTR(64076, ": on your back\n"));
					// else
					// BotSayTeam(": I'm with you\n");
				}
				else
				{
					qc::BotSayTeam(QSTR(64077, ": I'm with you\n"));
					// bot_start_topic(0);
				}
				qc::bot_start_topic(0.0f);
			}
			// else if(b_topic == 5)
			break;
		case 5:
			// if(b_originator == self)
			if (G->b_originator == G->self)
			{
				// if(r < 3)
				if (r < 3.0f)
				{
					// BotSayTeam(": I need help\n");
					qc::BotSayTeam(QSTR(64078, ": I need help\n"));
					// else
					// BotSayTeam(": need backup\n");
				}
				else
				{
					qc::BotSayTeam(QSTR(64079, ": need backup\n"));
					// bot_start_topic(0);
				}
				qc::bot_start_topic(0.0f);
			}
			// else if(b_topic == 6)
			break;
		case 6:
			// if(b_originator == self)
			if (G->b_originator == G->self)
			{
				// if(r == 1)
				if (r == 1.0f)
				{
					// BotSay(": sun got in my eyes\n");
					qc::BotSay(QSTR(64080, ": sun got in my eyes\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 2)
				}
				else if (r == 2.0f)
				{
					// BotSay(": mouse needs cleaning\n");
					qc::BotSay(QSTR(64081, ": mouse needs cleaning\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 3)
				}
				else if (r == 3.0f)
				{
					// BotSay(": i meant to do that\n");
					qc::BotSay(QSTR(64082, ": i meant to do that\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 4)
				}
				else if (r == 4.0f)
				{
					// BotSay(": lag\n");
					qc::BotSay(QSTR(64083, ": lag\n"));
					// bot_start_topic(11);
					qc::bot_start_topic(11.0f);
					// else if(r == 5)
				}
				else if (r == 5.0f)
				{
					// BotSay(": killer lag\n");
					qc::BotSay(QSTR(64084, ": killer lag\n"));
					// bot_start_topic(11);
					qc::bot_start_topic(11.0f);
					// else
					// BotSay(": 100% lag\n");
				}
				else
				{
					qc::BotSay(QSTR(64085, ": 100% lag\n"));
					// bot_start_topic(11);
					qc::bot_start_topic(11.0f);
					// else if(b_topic == 7)
				}
			}
			break;
		case 7:
			// if(r == 1)
			if (r == 1.0f)
			{
				// BotSay(": gg\n");
				qc::BotSay(QSTR(64086, ": gg\n"));
				// else if(r == 2)
			}
			else if (r == 2.0f)
			{
				// BotSay(": gg all\n");
				qc::BotSay(QSTR(64087, ": gg all\n"));
				// else if(r == 3)
			}
			else if (r == 3.0f)
			{
				// BotSay(": that was fun\n");
				qc::BotSay(QSTR(64088, ": that was fun\n"));
				// else if(r == 4)
			}
			else if (r == 4.0f)
			{
				// BotSay(": good game\n");
				qc::BotSay(QSTR(64089, ": good game\n"));
				// else if(r == 5)
			}
			else if (r == 5.0f)
			{
				// BotSay(": pah\n");
				qc::BotSay(QSTR(64090, ": pah\n"));
				// else
				// BotSay(": hrm\n");
			}
			else
			{
				qc::BotSay(QSTR(64091, ": hrm\n"));
				// bot_start_topic(0);
			}
			qc::bot_start_topic(0.0f);
			// else if(b_topic == 8)
			break;
		case 8:
			// if(b_originator != self)
			if (G->b_originator != G->self)
			{
				// if(r == 1)
				if (r == 1.0f)
				{
					// BotSay(": heya\n");
					qc::BotSay(QSTR(64092, ": heya\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 2)
				}
				else if (r == 2.0f)
				{
					// BotSay(": welcome\n");
					qc::BotSay(QSTR(64093, ": welcome\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 3)
				}
				else if (r == 3.0f)
				{
					// BotSayInit();
					qc::BotSayInit();
					// BotSay2(": hi ");
					qc::BotSay2(QSTR(64094, ": hi "));
					// BotSay2(b_originator.netname);
					qc::BotSay2(QI(E(G->b_originator)->netname.bits ()));
					// BotSay2("\n");
					qc::BotSay2(QSTR(53510, "\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 4)
				}
				else if (r == 4.0f)
				{
					// BotSayInit();
					qc::BotSayInit();
					// BotSay2(": hey ");
					qc::BotSay2(QSTR(64095, ": hey "));
					// BotSay2(b_originator.netname);
					qc::BotSay2(QI(E(G->b_originator)->netname.bits ()));
					// BotSay2("\n");
					qc::BotSay2(QSTR(53510, "\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 5)
				}
				else if (r == 5.0f)
				{
					// BotSay(": howdy\n");
					qc::BotSay(QSTR(64096, ": howdy\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else
					// BotSay(": lo\n");
				}
				else
				{
					qc::BotSay(QSTR(64097, ": lo\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(b_topic == 9)
				}
			}
			break;
		case 9:
			// if(b_originator != self)
			if (G->b_originator != G->self)
			{
				// if(r == 1)
				if (r == 1.0f)
				{
					// BotSay(": hah\n");
					qc::BotSay(QSTR(64098, ": hah\n"));
					// else if(r == 2)
				}
				else if (r == 2.0f)
				{
					// BotSay(": heheh\n");
					qc::BotSay(QSTR(64099, ": heheh\n"));
					// else if(r == 3)
				}
				else if (r == 3.0f)
				{
					// BotSayInit();
					qc::BotSayInit();
					// BotSay2(": good work ");
					qc::BotSay2(QSTR(64100, ": good work "));
					// BotSay2(b_originator.netname);
					qc::BotSay2(QI(E(G->b_originator)->netname.bits ()));
					// BotSay2("\n");
					qc::BotSay2(QSTR(53510, "\n"));
					// else if(r == 4)
				}
				else if (r == 4.0f)
				{
					// BotSayInit();
					qc::BotSayInit();
					// BotSay2(": nice1 ");
					qc::BotSay2(QSTR(64101, ": nice1 "));
					// BotSay2(b_originator.netname);
					qc::BotSay2(QI(E(G->b_originator)->netname.bits ()));
					// BotSay2("\n");
					qc::BotSay2(QSTR(53510, "\n"));
					// else if(r == 5)
				}
				else if (r == 5.0f)
				{
					// BotSay(": lol\n");
					qc::BotSay(QSTR(64102, ": lol\n"));
					// else
					// BotSay(": :)\n");
				}
				else
				{
					qc::BotSay(QSTR(64103, ": :)\n"));
					// b_topic = 6;
				}
				G->b_topic = 6.0f;
			}
			// else if(b_topic == 10)
			break;
		case 10:
			// if(b_originator != self)
			if (G->b_originator != G->self)
			{
				// if(r == 1)
				if (r == 1.0f)
				{
					// BotSay(": have a nice dip?\n");
					qc::BotSay(QSTR(64104, ": have a nice dip?\n"));
					// else if(r == 2)
				}
				else if (r == 2.0f)
				{
					// BotSay(": bah I hate levels with lava\n");
					qc::BotSay(QSTR(64105, ": bah I hate levels with lava\n"));
					// else if(r == 3)
				}
				else if (r == 3.0f)
				{
					// BotSayInit();
					qc::BotSayInit();
					// BotSay2(": good job ");
					qc::BotSay2(QSTR(64106, ": good job "));
					// BotSay2(b_originator.netname);
					qc::BotSay2(QI(E(G->b_originator)->netname.bits ()));
					// BotSay2("\n");
					qc::BotSay2(QSTR(53510, "\n"));
					// else if(r == 4)
				}
				else if (r == 4.0f)
				{
					// BotSayInit();
					qc::BotSayInit();
					// BotSay2(": nice backflip ");
					qc::BotSay2(QSTR(64107, ": nice backflip "));
					// BotSay2(b_originator.netname);
					qc::BotSay2(QI(E(G->b_originator)->netname.bits ()));
					// BotSay2("\n");
					qc::BotSay2(QSTR(53510, "\n"));
					// else if(r == 5)
				}
				else if (r == 5.0f)
				{
					// BotSay(": watch your step\n");
					qc::BotSay(QSTR(64108, ": watch your step\n"));
					// else
					// BotSay(": hehe\n");
				}
				else
				{
					qc::BotSay(QSTR(64109, ": hehe\n"));
					// b_topic = 6;
				}
				G->b_topic = 6.0f;
			}
			// else if(b_topic == 11)
			break;
		case 11:
			// if(b_originator != self)
			if (G->b_originator != G->self)
			{
				// if(r == 1)
				if (r == 1.0f)
				{
					// BotSayInit();
					qc::BotSayInit();
					// BotSay2(": yeah right ");
					qc::BotSay2(QSTR(64110, ": yeah right "));
					// BotSay2(b_originator.netname);
					qc::BotSay2(QI(E(G->b_originator)->netname.bits ()));
					// BotSay2("\n");
					qc::BotSay2(QSTR(53510, "\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 2)
				}
				else if (r == 2.0f)
				{
					// BotSay(": ping\n");
					qc::BotSay(QSTR(64111, ": ping\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 3)
				}
				else if (r == 3.0f)
				{
					// BotSay(": shuddup, you're an lpb\n");
					qc::BotSay(QSTR(64112, ": shuddup, you're an lpb\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 4)
				}
				else if (r == 4.0f)
				{
					// BotSay(": lag my eye\n");
					qc::BotSay(QSTR(64113, ": lag my eye\n"));
					// bot_start_topic(0);
					qc::bot_start_topic(0.0f);
					// else if(r == 5)
				}
				else if (r == 5.0f)
				{
					// BotSay(": yeah\n");
					qc::BotSay(QSTR(64114, ": yeah\n"));
					// bot_start_topic(11);
					qc::bot_start_topic(11.0f);
					// else
					// BotSay(": totally\n");
				}
				else
				{
					qc::BotSay(QSTR(64115, ": totally\n"));
					// bot_start_topic(11);
					qc::bot_start_topic(11.0f);
					// self.b_chattime = 0;
				}
			}
			break;
		}
		self.set (&qfields::b_chattime, 0.0f);
		// };
		return;
	}
	// else if(b_topic)
	if (G->b_topic != 0.0f)
	{
		// if(random() < 0.5)
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// if(self == b_originator)
			if (G->self == G->b_originator)
			{
				// if(b_topic <= 7)
				if (!(G->b_topic <= 7.0f)) goto s434648;
				// self.b_chattime = time + 2;
				self.set (&qfields::b_chattime, G->time + 2.0f);
				// };
				return;
			}
			// if(b_topic >= 7)
			if (G->b_topic >= 7.0f)
			{
				// self.b_chattime = time + 2;
				self.set (&qfields::b_chattime, G->time + 2.0f);
			}
			// };
		}
	}
s434648:
}

// frikbot/bot_misc.qc:535
void KickABot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::KickABot, 4);
	int ty;
	// ty = find(world, classname, "player");
	ty = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (ty != world)
	for (;;)
	{
		frame.loop (2);
		if (!(ty != G->world.ofs ())) break;
		// if(!(ty.ishuman))
		if (!QI(E(ty)->ishuman))
		{
			// BotDisconnect(ty);
			qc::BotDisconnect(ty);
			// ty.ishuman = TRUE;
			Ent (ty).set (&qfields::ishuman, G->TRUE_);
			// ty = world;
			ty = G->world.ofs ();
			// else
			continue;
		}
		// ty = find(ty, classname, "player");
		ty = QBUILTINI(qb::find, ty, fld::classname, QSTR(53483, "player"));
	}
	// }
	// };
}

// frikbot/bot_misc.qc:565
glm::vec3 realorigin (int ent)
{
	const FnFrame frame (fnum::realorigin, 5);
	// return (ent.absmin + ent.absmax) * 0.5;
	return (E(ent)->absmin + E(ent)->absmax) * 0.5f;
}

// frikbot/bot_misc.qc:582
float fisible (int targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fisible, 2);
	const Ent self = game::self ();
	float thruwater, pc1, pc2;
	glm::vec3 org, spot1;
	// vector org = realorigin(targ);
	org = qc::realorigin(targ);
	// vector spot1 = self.origin + self.view_ofs;
	spot1 = self->origin + self->view_ofs;
	// if(targ.solid == SOLID_BSP)
	if (E(targ)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// traceline(spot1, org, TRUE, self);
		QBUILTIN(qb::traceline, spot1, org, G->TRUE_, G->self);
		// if(trace_ent == targ)
		if (G->trace_ent.ofs () == targ)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// else if(trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// return FALSE;
		return 0.0f;
	}
	// float pc1 = pointcontents(org);
	pc1 = QBUILTINF(qb::pointcontents, org);
	// float pc2 = pointcontents(spot1);
	pc2 = QBUILTINF(qb::pointcontents, spot1);
	// if(targ.classname == "player")
	if (QCPP_SEQ(E(targ)->classname, QSTR(53483, "player")))
	{
		// thruwater = FALSE;
		thruwater = G->cVR_OffHand;
		// else if(pc1 == CONTENT_LAVA)
	}
	else
	{
		if (pc1 == G->CONTENT_LAVA_)
		{
			// return FALSE;
			return 0.0f;
		}
		// thruwater = TRUE;
		thruwater = G->TRUE_;
		// if(pc1 < -1) // targ's origin is in water or other liquid
	}
	if (pc1 < -1.0f)
	{
		// if(pc2 != pc1)
		if (!(pc2 != pc1)) goto s434759;
		// traceline (spot1, org + targ.mins, TRUE, self);
		QBUILTIN(qb::traceline, spot1, org + E(targ)->mins, G->TRUE_, G->self);
		// if(trace_inopen)
		if (G->trace_inopen != 0.0f)
		{
			// if(trace_inwater)
			if (G->trace_inwater != 0.0f)
			{
				// if(!thruwater)
				if (!QI(thruwater))
				{
					// return FALSE;
					return 0.0f;
				}
				// if(trace_ent == targ)
			}
		}
		if (G->trace_ent.ofs () == targ)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// else if(trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// return FALSE;
		return 0.0f;
	}
	// if(pc2 != pc1)
	if (pc2 != pc1)
	{
		// traceline (spot1, org + targ.maxs, TRUE, self);
		QBUILTIN(qb::traceline, spot1, org + E(targ)->maxs, G->TRUE_, G->self);
		// if(trace_inopen)
		if (G->trace_inopen != 0.0f)
		{
			// if(trace_inwater)
			if (G->trace_inwater != 0.0f)
			{
				// if(!thruwater)
				if (!QI(thruwater))
				{
					// return FALSE;
					return 0.0f;
				}
				// if(trace_ent == targ)
			}
		}
		if (G->trace_ent.ofs () == targ)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// else if(trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// return FALSE;
		return 0.0f;
	}
	// traceline (spot1, org, TRUE, self);
s434759:
	QBUILTIN(qb::traceline, spot1, org, G->TRUE_, G->self);
	// if(trace_ent == targ)
	if (G->trace_ent.ofs () == targ)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// else if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// traceline (spot1, org + targ.maxs, TRUE, self);
	QBUILTIN(qb::traceline, spot1, org + E(targ)->maxs, G->TRUE_, G->self);
	// if(trace_ent == targ)
	if (G->trace_ent.ofs () == targ)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// else if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// traceline (spot1, org + targ.mins, TRUE, self);
	QBUILTIN(qb::traceline, spot1, org + E(targ)->mins, G->TRUE_, G->self);
	// if(trace_ent == targ)
	if (G->trace_ent.ofs () == targ)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// else if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_misc.qc:677
float wisible (int targ1, int targ2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wisible, 3);
	int ignore;
	glm::vec3 spot1, spot2;
	// spot1 = targ1.origin;
	spot1 = E(targ1)->origin;
	// spot2 = realorigin(targ2);
	spot2 = qc::realorigin(targ2);
	// ignore = self;
	ignore = G->self.ofs ();
	// traceline (spot1, spot2, TRUE, ignore);
s434802:
	frame.loop (5);
	QBUILTIN(qb::traceline, spot1, spot2, G->TRUE_, ignore);
	// spot1 = realorigin(trace_ent);
	spot1 = qc::realorigin(G->trace_ent.ofs ());
	// ignore = trace_ent;
	ignore = G->trace_ent.ofs ();
	// } while ((trace_ent != world) && (trace_fraction != 1));
	if ((G->trace_ent != G->world) && (G->trace_fraction != 1.0f)) goto s434802;
	// if(trace_endpos == spot2)
	if (qveq(G->trace_endpos, spot2))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_misc.qc:710
float sisible (int targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sisible, 5);
	const Ent self = game::self ();
	// traceline(self.origin, targ.origin, TRUE, self);
	QBUILTIN(qb::traceline, self->origin, E(targ)->origin, G->TRUE_, G->self);
	// if(trace_ent == targ)
	if (G->trace_ent.ofs () == targ)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// else if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_misc.qc:731
float angcomp (float y1, float y2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::angcomp, 2);
	float answer;
	// y1 = anglemod(y1);
	y1 = QBUILTINF(qb::anglemod, y1);
	// y2 = anglemod(y2);
	y2 = QBUILTINF(qb::anglemod, y2);
	// answer = y1 - y2;
	answer = y1 - y2;
	// if(answer > 180)
	if (answer > 180.0f)
	{
		// answer = answer - 360;
		answer = answer - 360.0f;
		// return answer;
		return answer;
	}
	// else if(answer < -180)
	if (answer < -180.0f)
	{
		// answer = answer + 360;
		answer = answer + 360.0f;
	}
	// return answer;
	return answer;
}

// frikbot/bot_misc.qc:754
float fov (int targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fov, 2);
	const Ent self = game::self ();
	float g_;
	glm::vec3 yawn;
	bool t2;
	// yawn = realorigin(targ);
	yawn = qc::realorigin(targ);
	// yawn = (yawn + targ.view_ofs) - (self.origin + self.view_ofs);
	yawn = (yawn + E(targ)->view_ofs) - (self->origin + self->view_ofs);
	// yawn = normalize(yawn);
	yawn = qbi::normalize(yawn);
	// yawn = vectoangles(yawn);
	yawn = QBUILTINV(qb::vectoangles, yawn);
	// g = angcomp(self.v_angle_x, yawn_x);
	g_ = qc::angcomp(self->v_angle.x, yawn.x);
	// if(fabs(g) > 45)
	t2 = qbi::fabs(g_) > 45.0f;
	if (t2)
	{
		// return FALSE;
		return 0.0f;
	}
	// g = angcomp(self.v_angle_y, yawn_y);
	g_ = qc::angcomp(self->v_angle.y, yawn.y);
	// if(fabs(g) > 60)
	t2 = qbi::fabs(g_) > 60.0f;
	if (t2)
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void BotName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::BotName (F(OFS_PARM0));
}
void PickARandomName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::PickARandomName ();
}
void bot_start_topic ()
{
	float *const qg = qcvm->globals;
	qc::bot_start_topic (F(OFS_PARM0));
	QCPP_DONEG();
}
void bot_chat ()
{
	float *const qg = qcvm->globals;
	qc::bot_chat ();
	QCPP_DONEG();
}
void KickABot ()
{
	float *const qg = qcvm->globals;
	qc::KickABot ();
	QCPP_DONEG();
}
void realorigin ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::realorigin (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void fisible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::fisible (I(OFS_PARM0));
}
void wisible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::wisible (I(OFS_PARM0), I(OFS_PARM1));
}
void sisible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::sisible (I(OFS_PARM0));
}
void angcomp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::angcomp (F(OFS_PARM0), F(OFS_PARM1));
}
void fov ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::fov (I(OFS_PARM0));
}
} // namespace qct
