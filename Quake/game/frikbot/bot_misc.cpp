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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bah_i_hate_levels_with_lava {64105}; // ": bah I hate levels with lava\n"
constexpr game::StrImm bishop {64046}; // "Bishop"
constexpr game::StrImm boy_this_is_laggy_nl {64065}; // ": boy this is laggy\n"
constexpr game::StrImm eat_that_nl {64073}; // ": eat that\n"
constexpr game::StrImm erwin {64056}; // "Erwin"
constexpr game::StrImm friendly_eyes_nl {64074}; // ": friendly eyes\n"
constexpr game::StrImm frikbot {64057}; // "FrikBot"
constexpr game::StrImm gg_all_nl {64087}; // ": gg all\n"
constexpr game::StrImm gg_nl {64086}; // ": gg\n"
constexpr game::StrImm good_game_nl {64089}; // ": good game\n"
constexpr game::StrImm good_job {64106}; // ": good job "
constexpr game::StrImm good_work {64100}; // ": good work "
constexpr game::StrImm gort {64051}; // "Gort"
constexpr game::StrImm gypsy {64059}; // "Gypsy"
constexpr game::StrImm hah_nl {64098}; // ": hah\n"
constexpr game::StrImm hal {64060}; // "Hal"
constexpr game::StrImm have_a_nice_dip_nl {64104}; // ": have a nice dip?\n"
constexpr game::StrImm hehe_nl {64109}; // ": hehe\n"
constexpr game::StrImm heheh_nl {64099}; // ": heheh\n"
constexpr game::StrImm hey {64095}; // ": hey "
constexpr game::StrImm hey_everyone_nl {64063}; // ": hey everyone\n"
constexpr game::StrImm heya_nl {64092}; // ": heya\n"
constexpr game::StrImm hi {64094}; // ": hi "
constexpr game::StrImm hi_everyone_nl {64067}; // ": hi everyone\n"
constexpr game::StrImm howdy_nl {64096}; // ": howdy\n"
constexpr game::StrImm hrm_nl {64091}; // ": hrm\n"
constexpr game::StrImm hudson {64048}; // "Hudson"
constexpr game::StrImm i_m_with_you_nl {64077}; // ": I'm with you\n"
constexpr game::StrImm i_meant_to_do_that_nl {64082}; // ": i meant to do that\n"
constexpr game::StrImm i_need_help_nl {64078}; // ": I need help\n"
constexpr game::StrImm i_rule_nl {64072}; // ": i rule\n"
constexpr game::StrImm j00_sawk_nl {64071}; // ": j00_sawk();\n"
constexpr game::StrImm killer_lag_nl {64084}; // ": killer lag\n"
constexpr game::StrImm krosis {64058}; // "Krosis"
constexpr game::StrImm kryten {64052}; // "Kryten"
constexpr game::StrImm lag_my_eye_nl {64113}; // ": lag my eye\n"
constexpr game::StrImm lag_nl {64083}; // ": lag\n"
constexpr game::StrImm lo_all_nl {64062}; // ": lo all\n"
constexpr game::StrImm lo_nl {64097}; // ": lo\n"
constexpr game::StrImm lol_nl {64102}; // ": lol\n"
constexpr game::StrImm lore {64049}; // "Lore"
constexpr game::StrImm marvin {64055}; // "Marvin"
constexpr game::StrImm max_ {64054}; // "Max"
constexpr game::StrImm mm_getting_some_lag_here_nl {64066}; // ": #mm getting some lag here\n"
constexpr game::StrImm mouse_needs_cleaning_nl {64081}; // ": mouse needs cleaning\n"
constexpr game::StrImm n100_lag_nl {64085}; // ": 100% lag\n"
constexpr game::StrImm need_backup_nl {64079}; // ": need backup\n"
constexpr game::StrImm nice1 {64101}; // ": nice1 "
constexpr game::StrImm nice_backflip {64107}; // ": nice backflip "
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_2 {64103}; // ": :)\n"
constexpr game::StrImm nomad {64047}; // "Nomad"
constexpr game::StrImm on_your_back_nl {64076}; // ": on your back\n"
constexpr game::StrImm pah_nl {64090}; // ": pah\n"
constexpr game::StrImm pimp_bot {64053}; // "Pimp Bot"
constexpr game::StrImm ping_nl {64111}; // ": ping\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm prepare_to_be_fragged_nl {64064}; // ": prepare to be fragged!\n"
constexpr game::StrImm random {64061}; // "Random"
constexpr game::StrImm servo {64050}; // "Servo"
constexpr game::StrImm shuddup_you_re_an_lpb_nl {64112}; // ": shuddup, you're an lpb\n"
constexpr game::StrImm sun_got_in_my_eyes_nl {64080}; // ": sun got in my eyes\n"
constexpr game::StrImm take_that_nl {64068}; // ": take that\n"
constexpr game::StrImm team_eyes_nl {64075}; // ": team eyes\n"
constexpr game::StrImm that_was_fun_nl {64088}; // ": that was fun\n"
constexpr game::StrImm totally_nl {64115}; // ": totally\n"
constexpr game::StrImm vincent {64045}; // "Vincent"
constexpr game::StrImm watch_your_step_nl {64108}; // ": watch your step\n"
constexpr game::StrImm welcome_nl {64093}; // ": welcome\n"
constexpr game::StrImm wh00p_nl {64070}; // ": wh00p\n"
constexpr game::StrImm yeah_nl {64114}; // ": yeah\n"
constexpr game::StrImm yeah_right {64110}; // ": yeah right "
constexpr game::StrImm yehaww_nl {64069}; // ": yehaww!\n"
} // namespace qstr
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
	QCPP_VM ();
	const FnFrame frame (fnum::BotName);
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
		return qstr::vincent;
	}
	// else if(r == 2)
	if (r == 2.0f)
	{
		// self.b_pants = 1;
		self.set (&qfields::b_pants, 1.0f);
		// self.b_shirt = 3;
		self.set (&qfields::b_shirt, 3.0f);
		// return "Bishop";
		return qstr::bishop;
	}
	// else if(r == 3)
	if (r == 3.0f)
	{
		// self.b_pants = 13;
		self.set (&qfields::b_pants, 13.0f);
		// self.b_shirt = 2;
		self.set (&qfields::b_shirt, 2.0f);
		// return "Nomad";
		return qstr::nomad;
	}
	// else if(r == 4)
	if (r == 4.0f)
	{
		// self.b_pants = 7;
		self.set (&qfields::b_pants, 7.0f);
		// self.b_shirt = 6;
		self.set (&qfields::b_shirt, 6.0f);
		// return "Hudson";
		return qstr::hudson;
	}
	// else if(r == 5)
	if (r == 5.0f)
	{
		// self.b_pants = 12;
		self.set (&qfields::b_pants, 12.0f);
		// self.b_shirt = 6;
		self.set (&qfields::b_shirt, 6.0f);
		// return "Lore";
		return qstr::lore;
	}
	// else if(r == 6)
	if (r == 6.0f)
	{
		// self.b_pants = 4;
		self.set (&qfields::b_pants, 4.0f);
		// self.b_shirt = 4;
		self.set (&qfields::b_shirt, 4.0f);
		// return "Servo";
		return qstr::servo;
	}
	// else if(r == 7)
	if (r == 7.0f)
	{
		// self.b_pants = 2;
		self.set (&qfields::b_pants, 2.0f);
		// self.b_shirt = 5;
		self.set (&qfields::b_shirt, 5.0f);
		// return "Gort";
		return qstr::gort;
	}
	// else if(r == 8)
	if (r == 8.0f)
	{
		// self.b_pants = 10;
		self.set (&qfields::b_pants, 10.0f);
		// self.b_shirt = 3;
		self.set (&qfields::b_shirt, 3.0f);
		// return "Kryten";
		return qstr::kryten;
	}
	// else if(r == 9)
	if (r == 9.0f)
	{
		// self.b_pants = 9;
		self.set (&qfields::b_pants, 9.0f);
		// self.b_shirt = 4;
		self.set (&qfields::b_shirt, 4.0f);
		// return "Pimp Bot";
		return qstr::pimp_bot;
	}
	// else if(r == 10)
	if (r == 10.0f)
	{
		// self.b_pants = 4;
		self.set (&qfields::b_pants, 4.0f);
		// self.b_shirt = 7;
		self.set (&qfields::b_shirt, 7.0f);
		// return "Max";
		return qstr::max_;
	}
	// else if(r == 11)
	if (r == 11.0f)
	{
		// self.b_pants = 3;
		self.set (&qfields::b_pants, 3.0f);
		// self.b_shirt = 11;
		self.set (&qfields::b_shirt, 11.0f);
		// return "Marvin";
		return qstr::marvin;
	}
	// else if(r == 12)
	if (r == 12.0f)
	{
		// self.b_pants = 13;
		self.set (&qfields::b_pants, 13.0f);
		// self.b_shirt = 12;
		self.set (&qfields::b_shirt, 12.0f);
		// return "Erwin";
		return qstr::erwin;
	}
	// else if(r == 13)
	if (r == 13.0f)
	{
		// self.b_pants = 11;
		self.set (&qfields::b_pants, 11.0f);
		// self.b_shirt = 2;
		self.set (&qfields::b_shirt, 2.0f);
		// return "FrikBot";
		return qstr::frikbot;
	}
	// else if(r == 14)
	if (r == 14.0f)
	{
		// self.b_pants = 0;
		self.set (&qfields::b_pants, 0.0f);
		// self.b_shirt = 2;
		self.set (&qfields::b_shirt, 2.0f);
		// return "Krosis";
		return qstr::krosis;
	}
	// else if(r == 15)
	if (r == 15.0f)
	{
		// self.b_pants = 8;
		self.set (&qfields::b_pants, 8.0f);
		// self.b_shirt = 9;
		self.set (&qfields::b_shirt, 9.0f);
		// return "Gypsy";
		return qstr::gypsy;
	}
	// self.b_pants = 5;
	self.set (&qfields::b_pants, 5.0f);
	// self.b_shirt = 10;
	self.set (&qfields::b_shirt, 10.0f);
	// return "Hal";
	return qstr::hal;
}

// frikbot/bot_misc.qc:154
Str PickARandomName (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PickARandomName);
	float y, test;
	int h, t;
	// if(bot_count > 16)
	if (G->bot_count > 16.0f)
	{
		// return "player";
		return qstr::player;
	}
	// string h = "Random";
	h = qstr::random.id ();
	// y = TRUE;
	y = G->TRUE_;
	// while(y)
	for (;;)
	{
		frame.loop ();
		if (!(y != 0.0f))
			break;
		// test = ceil(random() * 16);
		test = qbi::ceil (qbi::random () * 16.0f);
		// h = BotName(test);
		h = qc::BotName (self, test).id ();
		// t = find(world, netname, h);
		t = bi::find (G->world, fld::netname, Str (h)).ofs ();
		// if(t == world)
		if (!(t == G->world.ofs ()))
			continue;
		// y = FALSE;
		y = G->cVR_OffHand;
	}
	// }
	// return h;
	return Str (h);
}

// frikbot/bot_misc.qc:200
void bot_start_topic (Ent self, float tpic)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_start_topic);
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// b_topic = tpic;
		G->b_topic = tpic;
		// b_originator = self;
		G->b_originator = self;
		// };
		return;
	}
	// b_topic = 0;
	G->b_topic = 0.0f;
	// };
}

// frikbot/bot_misc.qc:211
void bot_chat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_chat);
	float r, t0;
	// if(b_options & OPT_NOCHAT)
	if ((float)((int)G->b_options & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return;
		return;
	}
	// r = ceil (random() * 6);
	r = qbi::ceil (qbi::random () * 6.0f);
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
		switch (qcpp_case (G->b_topic))
		{
			case 1:
            // if(b_originator == self)
				if (G->b_originator == self)
				{
                // if(r == 1)
					switch (qcpp_case (r))
					{
						case 1:
                    // BotSay(": lo all\n");
							qc::BotSay (self, qstr::lo_all_nl);
                    // bot_start_topic(8);
							qc::bot_start_topic (self, 8.0f);
                    // else if(r == 2)
							break;
						case 2:
                    // BotSay(": hey everyone\n");
							qc::BotSay (self, qstr::hey_everyone_nl);
                    // bot_start_topic(8);
							qc::bot_start_topic (self, 8.0f);
                    // else if(r == 3)
							break;
						case 3:
                    // BotSay(": prepare to be fragged!\n");
							qc::BotSay (self, qstr::prepare_to_be_fragged_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 4)
							break;
						case 4:
                    // BotSay(": boy this is laggy\n");
							qc::BotSay (self, qstr::boy_this_is_laggy_nl);
                    // bot_start_topic(11);
							qc::bot_start_topic (self, 11.0f);
                    // else if(r == 5)
							break;
						case 5:
                    // BotSay(": #mm getting some lag here\n");
							qc::BotSay (self, qstr::mm_getting_some_lag_here_nl);
                    // bot_start_topic(11);
							qc::bot_start_topic (self, 11.0f);
                    // else
                    // BotSay(": hi everyone\n");
							break;
						default:
							qc::BotSay (self, qstr::hi_everyone_nl);
                    // bot_start_topic(8);
							qc::bot_start_topic (self, 8.0f);
                    // else if(b_topic == 2)
							break;
					}
				}
				break;
			case 2:
            // if(b_originator == self)
				if (G->b_originator == self)
				{
                // if(r == 1)
					switch (qcpp_case (r))
					{
						case 1:
                    // BotSay(": take that\n");
							qc::BotSay (self, qstr::take_that_nl);
                    // else if(r == 2)
							break;
						case 2:
                    // BotSay(": yehaww!\n");
							qc::BotSay (self, qstr::yehaww_nl);
                    // else if(r == 3)
							break;
						case 3:
                    // BotSay(": wh00p\n");
							qc::BotSay (self, qstr::wh00p_nl);
                    // else if(r == 4)
							break;
						case 4:
                    // BotSay(": j00_sawk();\n");
							qc::BotSay (self, qstr::j00_sawk_nl);
                    // else if(r == 5)
							break;
						case 5:
                    // BotSay(": i rule\n");
							qc::BotSay (self, qstr::i_rule_nl);
                    // else
                    // BotSay(": eat that\n");
							break;
						default:
							qc::BotSay (self, qstr::eat_that_nl);
                    // bot_start_topic(0);
							break;
					}
					qc::bot_start_topic (self, 0.0f);
				}
            // else if(b_topic == 3)
				break;
			case 3:
            // if(b_originator == self)
				if (G->b_originator == self)
				{
                // if(r < 3)
					if (r < 3.0f)
					{
                    // BotSayTeam(": friendly eyes\n");
						qc::BotSayTeam (self, qstr::friendly_eyes_nl);
                    // else
                    // BotSayTeam(": team eyes\n");
					}
					else
					{
						qc::BotSayTeam (self, qstr::team_eyes_nl);
                    // bot_start_topic(0);
					}
					qc::bot_start_topic (self, 0.0f);
				}
            // else if(b_topic == 4)
				break;
			case 4:
            // if(b_originator == self)
				if (G->b_originator == self)
				{
                // if(r < 3)
					if (r < 3.0f)
					{
                    // BotSayTeam(": on your back\n");
						qc::BotSayTeam (self, qstr::on_your_back_nl);
                    // else
                    // BotSayTeam(": I'm with you\n");
					}
					else
					{
						qc::BotSayTeam (self, qstr::i_m_with_you_nl);
                    // bot_start_topic(0);
					}
					qc::bot_start_topic (self, 0.0f);
				}
            // else if(b_topic == 5)
				break;
			case 5:
            // if(b_originator == self)
				if (G->b_originator == self)
				{
                // if(r < 3)
					if (r < 3.0f)
					{
                    // BotSayTeam(": I need help\n");
						qc::BotSayTeam (self, qstr::i_need_help_nl);
                    // else
                    // BotSayTeam(": need backup\n");
					}
					else
					{
						qc::BotSayTeam (self, qstr::need_backup_nl);
                    // bot_start_topic(0);
					}
					qc::bot_start_topic (self, 0.0f);
				}
            // else if(b_topic == 6)
				break;
			case 6:
            // if(b_originator == self)
				if (G->b_originator == self)
				{
                // if(r == 1)
					switch (qcpp_case (r))
					{
						case 1:
                    // BotSay(": sun got in my eyes\n");
							qc::BotSay (self, qstr::sun_got_in_my_eyes_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 2)
							break;
						case 2:
                    // BotSay(": mouse needs cleaning\n");
							qc::BotSay (self, qstr::mouse_needs_cleaning_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 3)
							break;
						case 3:
                    // BotSay(": i meant to do that\n");
							qc::BotSay (self, qstr::i_meant_to_do_that_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 4)
							break;
						case 4:
                    // BotSay(": lag\n");
							qc::BotSay (self, qstr::lag_nl);
                    // bot_start_topic(11);
							qc::bot_start_topic (self, 11.0f);
                    // else if(r == 5)
							break;
						case 5:
                    // BotSay(": killer lag\n");
							qc::BotSay (self, qstr::killer_lag_nl);
                    // bot_start_topic(11);
							qc::bot_start_topic (self, 11.0f);
                    // else
                    // BotSay(": 100% lag\n");
							break;
						default:
							qc::BotSay (self, qstr::n100_lag_nl);
                    // bot_start_topic(11);
							qc::bot_start_topic (self, 11.0f);
                    // else if(b_topic == 7)
							break;
					}
				}
				break;
			case 7:
            // if(r == 1)
				switch (qcpp_case (r))
				{
					case 1:
                // BotSay(": gg\n");
						qc::BotSay (self, qstr::gg_nl);
                // else if(r == 2)
						break;
					case 2:
                // BotSay(": gg all\n");
						qc::BotSay (self, qstr::gg_all_nl);
                // else if(r == 3)
						break;
					case 3:
                // BotSay(": that was fun\n");
						qc::BotSay (self, qstr::that_was_fun_nl);
                // else if(r == 4)
						break;
					case 4:
                // BotSay(": good game\n");
						qc::BotSay (self, qstr::good_game_nl);
                // else if(r == 5)
						break;
					case 5:
                // BotSay(": pah\n");
						qc::BotSay (self, qstr::pah_nl);
                // else
                // BotSay(": hrm\n");
						break;
					default:
						qc::BotSay (self, qstr::hrm_nl);
                // bot_start_topic(0);
						break;
				}
				qc::bot_start_topic (self, 0.0f);
            // else if(b_topic == 8)
				break;
			case 8:
            // if(b_originator != self)
				if (G->b_originator != self)
				{
                // if(r == 1)
					switch (qcpp_case (r))
					{
						case 1:
                    // BotSay(": heya\n");
							qc::BotSay (self, qstr::heya_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 2)
							break;
						case 2:
                    // BotSay(": welcome\n");
							qc::BotSay (self, qstr::welcome_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 3)
							break;
						case 3:
                    // BotSayInit();
							qc::BotSayInit (self);
                    // BotSay2(": hi ");
							qc::BotSay2 (qstr::hi);
                    // BotSay2(b_originator.netname);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
                    // BotSay2("\n");
							qc::BotSay2 (qstr::nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 4)
							break;
						case 4:
                    // BotSayInit();
							qc::BotSayInit (self);
                    // BotSay2(": hey ");
							qc::BotSay2 (qstr::hey);
                    // BotSay2(b_originator.netname);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
                    // BotSay2("\n");
							qc::BotSay2 (qstr::nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 5)
							break;
						case 5:
                    // BotSay(": howdy\n");
							qc::BotSay (self, qstr::howdy_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else
                    // BotSay(": lo\n");
							break;
						default:
							qc::BotSay (self, qstr::lo_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(b_topic == 9)
							break;
					}
				}
				break;
			case 9:
            // if(b_originator != self)
				if (G->b_originator != self)
				{
                // if(r == 1)
					switch (qcpp_case (r))
					{
						case 1:
                    // BotSay(": hah\n");
							qc::BotSay (self, qstr::hah_nl);
                    // else if(r == 2)
							break;
						case 2:
                    // BotSay(": heheh\n");
							qc::BotSay (self, qstr::heheh_nl);
                    // else if(r == 3)
							break;
						case 3:
                    // BotSayInit();
							qc::BotSayInit (self);
                    // BotSay2(": good work ");
							qc::BotSay2 (qstr::good_work);
                    // BotSay2(b_originator.netname);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
                    // BotSay2("\n");
							qc::BotSay2 (qstr::nl);
                    // else if(r == 4)
							break;
						case 4:
                    // BotSayInit();
							qc::BotSayInit (self);
                    // BotSay2(": nice1 ");
							qc::BotSay2 (qstr::nice1);
                    // BotSay2(b_originator.netname);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
                    // BotSay2("\n");
							qc::BotSay2 (qstr::nl);
                    // else if(r == 5)
							break;
						case 5:
                    // BotSay(": lol\n");
							qc::BotSay (self, qstr::lol_nl);
                    // else
                    // BotSay(": :)\n");
							break;
						default:
							qc::BotSay (self, qstr::nl_2);
                    // b_topic = 6;
							break;
					}
					G->b_topic = 6.0f;
				}
            // else if(b_topic == 10)
				break;
			case 10:
            // if(b_originator != self)
				if (G->b_originator != self)
				{
                // if(r == 1)
					switch (qcpp_case (r))
					{
						case 1:
                    // BotSay(": have a nice dip?\n");
							qc::BotSay (self, qstr::have_a_nice_dip_nl);
                    // else if(r == 2)
							break;
						case 2:
                    // BotSay(": bah I hate levels with lava\n");
							qc::BotSay (self, qstr::bah_i_hate_levels_with_lava);
                    // else if(r == 3)
							break;
						case 3:
                    // BotSayInit();
							qc::BotSayInit (self);
                    // BotSay2(": good job ");
							qc::BotSay2 (qstr::good_job);
                    // BotSay2(b_originator.netname);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
                    // BotSay2("\n");
							qc::BotSay2 (qstr::nl);
                    // else if(r == 4)
							break;
						case 4:
                    // BotSayInit();
							qc::BotSayInit (self);
                    // BotSay2(": nice backflip ");
							qc::BotSay2 (qstr::nice_backflip);
                    // BotSay2(b_originator.netname);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
                    // BotSay2("\n");
							qc::BotSay2 (qstr::nl);
                    // else if(r == 5)
							break;
						case 5:
                    // BotSay(": watch your step\n");
							qc::BotSay (self, qstr::watch_your_step_nl);
                    // else
                    // BotSay(": hehe\n");
							break;
						default:
							qc::BotSay (self, qstr::hehe_nl);
                    // b_topic = 6;
							break;
					}
					G->b_topic = 6.0f;
				}
            // else if(b_topic == 11)
				break;
			case 11:
            // if(b_originator != self)
				if (G->b_originator != self)
				{
                // if(r == 1)
					switch (qcpp_case (r))
					{
						case 1:
                    // BotSayInit();
							qc::BotSayInit (self);
                    // BotSay2(": yeah right ");
							qc::BotSay2 (qstr::yeah_right);
                    // BotSay2(b_originator.netname);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
                    // BotSay2("\n");
							qc::BotSay2 (qstr::nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 2)
							break;
						case 2:
                    // BotSay(": ping\n");
							qc::BotSay (self, qstr::ping_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 3)
							break;
						case 3:
                    // BotSay(": shuddup, you're an lpb\n");
							qc::BotSay (self, qstr::shuddup_you_re_an_lpb_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 4)
							break;
						case 4:
                    // BotSay(": lag my eye\n");
							qc::BotSay (self, qstr::lag_my_eye_nl);
                    // bot_start_topic(0);
							qc::bot_start_topic (self, 0.0f);
                    // else if(r == 5)
							break;
						case 5:
                    // BotSay(": yeah\n");
							qc::BotSay (self, qstr::yeah_nl);
                    // bot_start_topic(11);
							qc::bot_start_topic (self, 11.0f);
                    // else
                    // BotSay(": totally\n");
							break;
						default:
							qc::BotSay (self, qstr::totally_nl);
                    // bot_start_topic(11);
							qc::bot_start_topic (self, 11.0f);
                    // self.b_chattime = 0;
							break;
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
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// if(self == b_originator)
			if (self == G->b_originator)
			{
				// if(b_topic <= 7)
				if (!(G->b_topic <= 7.0f))
				{
					return;
				}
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
}

// frikbot/bot_misc.qc:535
void KickABot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::KickABot);
	int ty;
	// ty = find(world, classname, "player");
	ty = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while (ty != world)
	for (;;)
	{
		frame.loop ();
		if (!(ty != G->world.ofs ()))
			break;
		// if(!(ty.ishuman))
		if (!QI (E (ty)->ishuman))
		{
			// BotDisconnect(ty);
			qc::BotDisconnect (Ent (ty));
			// ty.ishuman = TRUE;
			Ent (ty).set (&qfields::ishuman, G->TRUE_);
			// ty = world;
			ty = G->world.ofs ();
			// else
			continue;
		}
		// ty = find(ty, classname, "player");
		ty = bi::find (Ent (ty), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}

// frikbot/bot_misc.qc:565
glm::vec3 realorigin (Ent ent)
{
	const FnFrame frame (fnum::realorigin);
	// return (ent.absmin + ent.absmax) * 0.5;
	return (E (ent)->absmin + E (ent)->absmax) * 0.5f;
}

// frikbot/bot_misc.qc:582
float fisible (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fisible);
	float thruwater, pc1, pc2;
	glm::vec3 org, spot1;
	// vector org = realorigin(targ);
	org = qc::realorigin (targ);
	// vector spot1 = self.origin + self.view_ofs;
	spot1 = self->origin + self->view_ofs;
	// if(targ.solid == SOLID_BSP)
	if (E (targ)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// traceline(spot1, org, TRUE, self);
		bi::traceline (spot1, org, G->TRUE_, self);
		// if(trace_ent == targ)
		if (G->trace_ent == targ)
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
	pc1 = bi::pointcontents (org);
	// float pc2 = pointcontents(spot1);
	pc2 = bi::pointcontents (spot1);
	// if(targ.classname == "player")
	if (QCPP_SEQ (E (targ)->classname, qstr::player))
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
		if (!(pc2 != pc1))
			goto s434759;
		// traceline (spot1, org + targ.mins, TRUE, self);
		bi::traceline (spot1, org + E (targ)->mins, G->TRUE_, self);
		// if(trace_inopen)
		if (G->trace_inopen != 0.0f)
		{
			// if(trace_inwater)
			if (G->trace_inwater != 0.0f)
			{
				// if(!thruwater)
				if (!QI (thruwater))
				{
					// return FALSE;
					return 0.0f;
				}
				// if(trace_ent == targ)
			}
		}
		if (G->trace_ent == targ)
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
		bi::traceline (spot1, org + E (targ)->maxs, G->TRUE_, self);
		// if(trace_inopen)
		if (G->trace_inopen != 0.0f)
		{
			// if(trace_inwater)
			if (G->trace_inwater != 0.0f)
			{
				// if(!thruwater)
				if (!QI (thruwater))
				{
					// return FALSE;
					return 0.0f;
				}
				// if(trace_ent == targ)
			}
		}
		if (G->trace_ent == targ)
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
	bi::traceline (spot1, org, G->TRUE_, self);
	// if(trace_ent == targ)
	if (G->trace_ent == targ)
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
	bi::traceline (spot1, org + E (targ)->maxs, G->TRUE_, self);
	// if(trace_ent == targ)
	if (G->trace_ent == targ)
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
	bi::traceline (spot1, org + E (targ)->mins, G->TRUE_, self);
	// if(trace_ent == targ)
	if (G->trace_ent == targ)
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
float wisible (Ent self, Ent targ1, Ent targ2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wisible);
	int ignore;
	glm::vec3 spot1, spot2;
	// spot1 = targ1.origin;
	spot1 = E (targ1)->origin;
	// spot2 = realorigin(targ2);
	spot2 = qc::realorigin (targ2);
	// ignore = self;
	ignore = self.ofs ();
	// traceline (spot1, spot2, TRUE, ignore);
	do
	{
		frame.loop ();
		bi::traceline (spot1, spot2, G->TRUE_, Ent (ignore));
		// spot1 = realorigin(trace_ent);
		spot1 = qc::realorigin (G->trace_ent);
		// ignore = trace_ent;
		ignore = G->trace_ent.ofs ();
		// } while ((trace_ent != world) && (trace_fraction != 1));
	} while ((G->trace_ent != G->world) && (G->trace_fraction != 1.0f));
	// if(trace_endpos == spot2)
	if (qveq (G->trace_endpos, spot2))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_misc.qc:710
float sisible (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sisible);
	// traceline(self.origin, targ.origin, TRUE, self);
	bi::traceline (self->origin, E (targ)->origin, G->TRUE_, self);
	// if(trace_ent == targ)
	if (G->trace_ent == targ)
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
	const FnFrame frame (fnum::angcomp);
	float answer;
	// y1 = anglemod(y1);
	y1 = bi::anglemod (y1);
	// y2 = anglemod(y2);
	y2 = bi::anglemod (y2);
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
float fov (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fov);
	float g_;
	glm::vec3 yawn;
	bool t2;
	// yawn = realorigin(targ);
	yawn = qc::realorigin (targ);
	// yawn = (yawn + targ.view_ofs) - (self.origin + self.view_ofs);
	yawn = (yawn + E (targ)->view_ofs) - (self->origin + self->view_ofs);
	// yawn = normalize(yawn);
	yawn = qbi::normalize (yawn);
	// yawn = vectoangles(yawn);
	yawn = bi::vectoangles (yawn);
	// g = angcomp(self.v_angle_x, yawn_x);
	g_ = qc::angcomp (self->v_angle.x, yawn.x);
	// if(fabs(g) > 45)
	t2 = qbi::fabs (g_) > 45.0f;
	if (t2)
	{
		// return FALSE;
		return 0.0f;
	}
	// g = angcomp(self.v_angle_y, yawn_y);
	g_ = qc::angcomp (self->v_angle.y, yawn.y);
	// if(fabs(g) > 60)
	t2 = qbi::fabs (g_) > 60.0f;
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
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::BotName (game::self (), F (OFS_PARM0)).id ();
}
void PickARandomName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::PickARandomName (game::self ()).id ();
}
void bot_start_topic ()
{
	float* const qg = qcvm->globals;
	qc::bot_start_topic (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void bot_chat ()
{
	float* const qg = qcvm->globals;
	qc::bot_chat (game::self ());
	QCPP_DONEG ();
}
void KickABot ()
{
	float* const qg = qcvm->globals;
	qc::KickABot ();
	QCPP_DONEG ();
}
void realorigin ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::realorigin (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void fisible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::fisible (game::self (), Ent (I (OFS_PARM0)));
}
void wisible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::wisible (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void sisible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::sisible (game::self (), Ent (I (OFS_PARM0)));
}
void angcomp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::angcomp (F (OFS_PARM0), F (OFS_PARM1));
}
void fov ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::fov (game::self (), Ent (I (OFS_PARM0)));
}
} // namespace qct
