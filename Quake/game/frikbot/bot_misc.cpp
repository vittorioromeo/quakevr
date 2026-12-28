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
	self.set (&qfields::b_num, r);
	if (r == 1.0f)
	{
		self.set (&qfields::b_pants, 11.0f);
		self.set (&qfields::b_shirt, 0.0f);
		return qstr::vincent;
	}
	if (r == 2.0f)
	{
		self.set (&qfields::b_pants, 1.0f);
		self.set (&qfields::b_shirt, 3.0f);
		return qstr::bishop;
	}
	if (r == 3.0f)
	{
		self.set (&qfields::b_pants, 13.0f);
		self.set (&qfields::b_shirt, 2.0f);
		return qstr::nomad;
	}
	if (r == 4.0f)
	{
		self.set (&qfields::b_pants, 7.0f);
		self.set (&qfields::b_shirt, 6.0f);
		return qstr::hudson;
	}
	if (r == 5.0f)
	{
		self.set (&qfields::b_pants, 12.0f);
		self.set (&qfields::b_shirt, 6.0f);
		return qstr::lore;
	}
	if (r == 6.0f)
	{
		self.set (&qfields::b_pants, 4.0f);
		self.set (&qfields::b_shirt, 4.0f);
		return qstr::servo;
	}
	if (r == 7.0f)
	{
		self.set (&qfields::b_pants, 2.0f);
		self.set (&qfields::b_shirt, 5.0f);
		return qstr::gort;
	}
	if (r == 8.0f)
	{
		self.set (&qfields::b_pants, 10.0f);
		self.set (&qfields::b_shirt, 3.0f);
		return qstr::kryten;
	}
	if (r == 9.0f)
	{
		self.set (&qfields::b_pants, 9.0f);
		self.set (&qfields::b_shirt, 4.0f);
		return qstr::pimp_bot;
	}
	if (r == 10.0f)
	{
		self.set (&qfields::b_pants, 4.0f);
		self.set (&qfields::b_shirt, 7.0f);
		return qstr::max_;
	}
	if (r == 11.0f)
	{
		self.set (&qfields::b_pants, 3.0f);
		self.set (&qfields::b_shirt, 11.0f);
		return qstr::marvin;
	}
	if (r == 12.0f)
	{
		self.set (&qfields::b_pants, 13.0f);
		self.set (&qfields::b_shirt, 12.0f);
		return qstr::erwin;
	}
	if (r == 13.0f)
	{
		self.set (&qfields::b_pants, 11.0f);
		self.set (&qfields::b_shirt, 2.0f);
		return qstr::frikbot;
	}
	if (r == 14.0f)
	{
		self.set (&qfields::b_pants, 0.0f);
		self.set (&qfields::b_shirt, 2.0f);
		return qstr::krosis;
	}
	if (r == 15.0f)
	{
		self.set (&qfields::b_pants, 8.0f);
		self.set (&qfields::b_shirt, 9.0f);
		return qstr::gypsy;
	}
	self.set (&qfields::b_pants, 5.0f);
	self.set (&qfields::b_shirt, 10.0f);
	return qstr::hal;
}

// frikbot/bot_misc.qc:154
Str PickARandomName (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PickARandomName);
	if (G->bot_count > 16.0f)
	{
		return qstr::player;
	}
	int h = qstr::random.id ();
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
	QCPP_VM ();
	const FnFrame frame (fnum::bot_start_topic);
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
	QCPP_VM ();
	const FnFrame frame (fnum::bot_chat);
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
							qc::BotSay (self, qstr::lo_all_nl);
							qc::bot_start_topic (self, 8.0f);
							break;
						case 2:
							qc::BotSay (self, qstr::hey_everyone_nl);
							qc::bot_start_topic (self, 8.0f);
							break;
						case 3:
							qc::BotSay (self, qstr::prepare_to_be_fragged_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 4:
							qc::BotSay (self, qstr::boy_this_is_laggy_nl);
							qc::bot_start_topic (self, 11.0f);
							break;
						case 5:
							qc::BotSay (self, qstr::mm_getting_some_lag_here_nl);
							qc::bot_start_topic (self, 11.0f);
							break;
						default:
							qc::BotSay (self, qstr::hi_everyone_nl);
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
							qc::BotSay (self, qstr::take_that_nl);
							break;
						case 2:
							qc::BotSay (self, qstr::yehaww_nl);
							break;
						case 3:
							qc::BotSay (self, qstr::wh00p_nl);
							break;
						case 4:
							qc::BotSay (self, qstr::j00_sawk_nl);
							break;
						case 5:
							qc::BotSay (self, qstr::i_rule_nl);
							break;
						default:
							qc::BotSay (self, qstr::eat_that_nl);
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
						qc::BotSayTeam (self, qstr::friendly_eyes_nl);
					}
					else
					{
						qc::BotSayTeam (self, qstr::team_eyes_nl);
					}
					qc::bot_start_topic (self, 0.0f);
				}
				break;
			case 4:
				if (G->b_originator == self)
				{
					if (r < 3.0f)
					{
						qc::BotSayTeam (self, qstr::on_your_back_nl);
					}
					else
					{
						qc::BotSayTeam (self, qstr::i_m_with_you_nl);
					}
					qc::bot_start_topic (self, 0.0f);
				}
				break;
			case 5:
				if (G->b_originator == self)
				{
					if (r < 3.0f)
					{
						qc::BotSayTeam (self, qstr::i_need_help_nl);
					}
					else
					{
						qc::BotSayTeam (self, qstr::need_backup_nl);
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
							qc::BotSay (self, qstr::sun_got_in_my_eyes_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 2:
							qc::BotSay (self, qstr::mouse_needs_cleaning_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 3:
							qc::BotSay (self, qstr::i_meant_to_do_that_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 4:
							qc::BotSay (self, qstr::lag_nl);
							qc::bot_start_topic (self, 11.0f);
							break;
						case 5:
							qc::BotSay (self, qstr::killer_lag_nl);
							qc::bot_start_topic (self, 11.0f);
							break;
						default:
							qc::BotSay (self, qstr::n100_lag_nl);
							qc::bot_start_topic (self, 11.0f);
							break;
					}
				}
				break;
			case 7:
				switch (qcpp_case (r))
				{
					case 1:
						qc::BotSay (self, qstr::gg_nl);
						break;
					case 2:
						qc::BotSay (self, qstr::gg_all_nl);
						break;
					case 3:
						qc::BotSay (self, qstr::that_was_fun_nl);
						break;
					case 4:
						qc::BotSay (self, qstr::good_game_nl);
						break;
					case 5:
						qc::BotSay (self, qstr::pah_nl);
						break;
					default:
						qc::BotSay (self, qstr::hrm_nl);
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
							qc::BotSay (self, qstr::heya_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 2:
							qc::BotSay (self, qstr::welcome_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 3:
							qc::BotSayInit (self);
							qc::BotSay2 (qstr::hi);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (qstr::nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 4:
							qc::BotSayInit (self);
							qc::BotSay2 (qstr::hey);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (qstr::nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 5:
							qc::BotSay (self, qstr::howdy_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						default:
							qc::BotSay (self, qstr::lo_nl);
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
							qc::BotSay (self, qstr::hah_nl);
							break;
						case 2:
							qc::BotSay (self, qstr::heheh_nl);
							break;
						case 3:
							qc::BotSayInit (self);
							qc::BotSay2 (qstr::good_work);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (qstr::nl);
							break;
						case 4:
							qc::BotSayInit (self);
							qc::BotSay2 (qstr::nice1);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (qstr::nl);
							break;
						case 5:
							qc::BotSay (self, qstr::lol_nl);
							break;
						default:
							qc::BotSay (self, qstr::nl_2);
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
							qc::BotSay (self, qstr::have_a_nice_dip_nl);
							break;
						case 2:
							qc::BotSay (self, qstr::bah_i_hate_levels_with_lava);
							break;
						case 3:
							qc::BotSayInit (self);
							qc::BotSay2 (qstr::good_job);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (qstr::nl);
							break;
						case 4:
							qc::BotSayInit (self);
							qc::BotSay2 (qstr::nice_backflip);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (qstr::nl);
							break;
						case 5:
							qc::BotSay (self, qstr::watch_your_step_nl);
							break;
						default:
							qc::BotSay (self, qstr::hehe_nl);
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
							qc::BotSay2 (qstr::yeah_right);
							qc::BotSay2 (Str (QI (E (G->b_originator)->netname.bits ())));
							qc::BotSay2 (qstr::nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 2:
							qc::BotSay (self, qstr::ping_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 3:
							qc::BotSay (self, qstr::shuddup_you_re_an_lpb_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 4:
							qc::BotSay (self, qstr::lag_my_eye_nl);
							qc::bot_start_topic (self, 0.0f);
							break;
						case 5:
							qc::BotSay (self, qstr::yeah_nl);
							qc::bot_start_topic (self, 11.0f);
							break;
						default:
							qc::BotSay (self, qstr::totally_nl);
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
	QCPP_VM ();
	const FnFrame frame (fnum::KickABot);
	int ty = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && (ty != G->world.ofs ()))
	{
		if (!QI (E (ty)->ishuman))
		{
			qc::BotDisconnect (Ent (ty));
			Ent (ty).set (&qfields::ishuman, 1.0f);
			ty = G->world.ofs ();
			continue;
		}
		ty = bi::find (Ent (ty), fld::classname, qstr::player).ofs ();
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
	QCPP_VM ();
	const FnFrame frame (fnum::fisible);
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
	if (QCPP_SEQ (E (targ)->classname, qstr::player))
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
	QCPP_VM ();
	const FnFrame frame (fnum::wisible);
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
	QCPP_VM ();
	const FnFrame frame (fnum::sisible);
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
	QCPP_VM ();
	const FnFrame frame (fnum::angcomp);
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
	QCPP_VM ();
	const FnFrame frame (fnum::fov);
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
