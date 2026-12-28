// ad_misc_textbook.cpp -- the game code of QuakeC's ad/ad_misc_textbook.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_misc_textbook.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int lip = 528;
constexpr int nextthink = 46;
constexpr int spawnflags = 89;
constexpr int ad_message4 = 3219;
constexpr int movetype = 8;
constexpr int angles = 19;
constexpr int angles_y = 20;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_book_idleb1 = 11256;
constexpr int ad_book_idleb2 = 11257;
constexpr int ad_book_idleb3 = 11258;
constexpr int ad_book_idleb4 = 11259;
constexpr int ad_book_idleb5 = 11260;
constexpr int ad_book_idleb6 = 11261;
constexpr int ad_book_idleb7 = 11262;
constexpr int ad_book_idleb8 = 11263;
constexpr int ad_book_idleb9 = 11264;
constexpr int ad_book_idleb10 = 11265;
constexpr int ad_book_idleb11 = 11266;
constexpr int ad_book_idleb12 = 11267;
constexpr int ad_book_idleb13 = 11268;
constexpr int ad_book_idleb14 = 11269;
constexpr int ad_book_idleb15 = 11270;
constexpr int ad_book_idleb16 = 11271;
constexpr int ad_book_idleb17 = 11272;
constexpr int ad_book_idleb18 = 11273;
constexpr int ad_book_idleb19 = 11274;
constexpr int ad_book_idleb20 = 11275;
constexpr int ad_book_idlec1 = 11276;
constexpr int ad_book_idlec2 = 11277;
constexpr int ad_book_idlec3 = 11278;
constexpr int ad_book_idlec4 = 11279;
constexpr int ad_book_idlec5 = 11280;
constexpr int ad_book_idlec6 = 11281;
constexpr int ad_book_idlec7 = 11282;
constexpr int ad_book_idlec8 = 11283;
constexpr int ad_book_idlec9 = 11284;
constexpr int ad_book_idlec10 = 11285;
constexpr int ad_book_idlec11 = 11286;
constexpr int ad_book_idlec12 = 11287;
constexpr int ad_book_idlec13 = 11288;
constexpr int ad_book_idlec14 = 11289;
constexpr int ad_book_idlec15 = 11290;
constexpr int ad_book_idlec16 = 11291;
constexpr int ad_book_idlec17 = 11292;
constexpr int ad_book_idlec18 = 11293;
constexpr int ad_book_idlec19 = 11294;
constexpr int ad_book_idlec20 = 11295;
constexpr int ad_book_closed1 = 11296;
constexpr int ad_book_closed2 = 11297;
constexpr int ad_book_closed3 = 11298;
constexpr int ad_book_closed4 = 11299;
constexpr int ad_book_closed5 = 11300;
constexpr int ad_book_closed6 = 11301;
constexpr int ad_book_closed7 = 11302;
constexpr int ad_book_closed8 = 11303;
constexpr int ad_book_closed9 = 11304;
constexpr int ad_book_closed10 = 11305;
constexpr int ad_book_closing1 = 11306;
constexpr int ad_book_closing2 = 11307;
constexpr int ad_book_closing3 = 11308;
constexpr int ad_book_closing4 = 11309;
constexpr int ad_book_closing5 = 11310;
constexpr int ad_book_closing6 = 11311;
constexpr int ad_book_closing7 = 11312;
constexpr int ad_book_closing8 = 11313;
constexpr int ad_book_closing9 = 11314;
constexpr int ad_book_closing10 = 11315;
constexpr int ad_book_stayopen1 = 11316;
constexpr int ad_book_stayopen2 = 11317;
constexpr int ad_book_stayopen3 = 11318;
constexpr int ad_book_stayopen4 = 11319;
constexpr int ad_book_stayopen5 = 11320;
constexpr int ad_book_stayopen6 = 11321;
constexpr int ad_book_stayopen7 = 11322;
constexpr int ad_book_stayopen8 = 11323;
constexpr int ad_book_stayopen9 = 11324;
constexpr int ad_book_stayopen10 = 11325;
constexpr int ad_book_finish = 11326;
constexpr int ad_book_open1 = 11327;
constexpr int ad_book_open2 = 11328;
constexpr int ad_book_open3 = 11329;
constexpr int ad_book_open4 = 11330;
constexpr int ad_book_open5 = 11331;
constexpr int ad_book_open6 = 11332;
constexpr int ad_book_open7 = 11333;
constexpr int ad_book_open8 = 11334;
constexpr int ad_book_open9 = 11335;
constexpr int ad_book_open10 = 11336;
constexpr int ad_book_opening1 = 11337;
constexpr int ad_book_opening2 = 11338;
constexpr int ad_book_opening3 = 11339;
constexpr int ad_book_opening4 = 11340;
constexpr int ad_book_opening5 = 11341;
constexpr int ad_book_opening6 = 11342;
constexpr int ad_book_opening7 = 11343;
constexpr int ad_book_opening8 = 11344;
constexpr int ad_book_opening9 = 11345;
constexpr int ad_book_opening10 = 11346;
constexpr int ad_info_book_fade = 11347;
constexpr int ad_info_book_fadesetup = 11348;
constexpr int ad_info_book_displaystory = 11349;
constexpr int ad_info_book_touch = 11350;
constexpr int ad_info_book_on = 11351;
constexpr int ad_info_book_off = 11352;
constexpr int ad_info_book_setup = 11353;
constexpr int ad_misc_textbook = 11354;
constexpr int ad_info_bookcont_setup = 11355;
constexpr int ad_misc_textstoryctrl = 11356;
constexpr int ad_misc_textstory = 11357;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chapters_found {68562}; // "........... Chapters found ("
constexpr game::StrImm despite_the_awful_might_of_the {68550}; // "Despite the awful might of the Elder\nWorld, you have ach..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm first_chapter_wrong_entity_nl {68561}; // "........... First chapter wrong entity!\n"
constexpr game::StrImm missing_controller_nl {68548}; // "........... Missing controller!\n"
constexpr game::StrImm missing_start_chapter_nl {68560}; // "........... Missing start chapter!\n"
constexpr game::StrImm missing_story_start_nl {68563}; // "........... Missing story start!\n"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm nl_nl {68549}; // "........................\n\n"
constexpr game::StrImm progs_misc_plinth1_mdl {68558}; // "progs/misc_plinth1.mdl"
constexpr game::StrImm progs_misc_plinth2_mdl {68559}; // "progs/misc_plinth2.mdl"
constexpr game::StrImm progs_misc_textbook_mdl {68557}; // "progs/misc_textbook.mdl"
constexpr game::StrImm story_controller_broken_nl_nl {68540}; // "Story controller broken!\n\n"
constexpr game::StrImm v_cshift_0_0_0 {68539}; // "v_cshift 0 0 0 "
constexpr game::StrImm waiting_for_story {68547}; // "Waiting for story!"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_misc_textbook.qc:97
static void ad_book_closed1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_book_closed1 = [$closed1, ad_book_closed2 ] {self.state = ad_MISCBOOK_CLOSED;
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	self.set (&qfields::state, qk::ad_MISCBOOK_CLOSED);
	// if (random() < 0.1 && self.ad_search_time < time) {
	t0 = QI (qbi::random () < 0.100000001f);
	if (t0)
	{
		t1 = self->ad_search_time < G->time;
	}
	if (QF (t0) && t1)
	{
		// self.ad_search_time = time + 2 + (random()*5);
		t0 = QI (G->time + 2.0f);
		t1 = qbi::random () * 5.0f;
		t0 = QI (QF (t0) + t1);
		self.set (&qfields::ad_search_time, QF (t0));
		// self.lefty = 1 - self.lefty;
		self.set (&qfields::lefty, 1.0f - self->lefty);
		// if (self.lefty > 0) ad_book_idleb1(); // Turn left and right
		if (self->lefty > 0.0f)
		{
			game::playFrame (G->ad_book_idleb1);
			// };
			return;
		}
		// else ad_book_idlec1();     // spin around
		game::playFrame (G->ad_book_idlec1);
	}
	// };
}

// ad/ad_misc_textbook.qc:118
static void ad_book_closing1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_book_closing1 = [$opening10, ad_book_closing2 ] {
	float t1;
	int t0;
	// self.state = ad_MISCBOOK_CLOSING;
	self.set (&qfields::state, qk::ad_MISCBOOK_CLOSING);
	// self.ad_search_time = time + 2 + (random()*5);
	t0 = QI (G->time + 2.0f);
	t1 = qbi::random () * 5.0f;
	t0 = QI (QF (t0) + t1);
	self.set (&qfields::ad_search_time, QF (t0));
	// };
}

// ad/ad_misc_textbook.qc:151
void ad_book_finish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_finish);
	// ad_info_book_fadesetup(-1);
	qc::ad_info_book_fadesetup (self, -1.0f);
	// if (self.enemy.flags & ad_FL_CLIENT) {
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// self.enemy.ad_suppressCenterPrint = ad_FALSE;
		self->enemy.set (&qfields::ad_suppressCenterPrint, 0.0f);
		// ad_centerprint(self.enemy, "");
		qc::ad_centerprint (self->enemy, qstr::empty);
	}
	// if (self.ad_pain_finished > 0) ad_book_stayopen1();
	if (self->ad_pain_finished > 0.0f)
	{
		game::playFrame (G->ad_book_stayopen1, self);
		// };
		return;
	}
	// else ad_book_closing1();
	game::playFrame (G->ad_book_closing1, self);
	// };
}

// ad/ad_misc_textbook.qc:166
static void ad_book_open2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_book_open2 = [$open2, ad_book_open3 ] {if (self.wait < time) ad_book_finish();};
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:168
static void ad_book_open4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_book_open4 = [$open4, ad_book_open5 ] {if (self.wait < time) ad_book_finish();};
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:170
static void ad_book_open6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_book_open6 = [$open6, ad_book_open7 ] {if (self.wait < time) ad_book_finish();};
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:172
static void ad_book_open8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_book_open8 = [$open8, ad_book_open9 ] {if (self.wait < time) ad_book_finish();};
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:174
static void ad_book_open10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_book_open10= [$open10, ad_book_open1 ] {if (self.wait < time) ad_book_finish();};
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:192
void ad_info_book_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_fade);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// self.lip = self.lip + (self.height * 4);
	t0 = self->lip + (self->height * 4.0f);
	t1 = QF (QCPP_ADDRESS (self, fld::lip, 532689));
	QCPP_STOREP (QI (t1), QI (t0));
	// if (self.lip <= 0) self.lip = 0;
	if (self->lip <= 0.0f)
	{
		self.set (&qfields::lip, 0.0f);
		// else if (self.lip >= ad_MISCBOOK_FADEOUT) self.lip = ad_MISCBOOK_FADEOUT;
	}
	else if (self->lip >= qk::ad_MISCBOOK_FADEOUT)
	{
		self.set (&qfields::lip, qk::ad_MISCBOOK_FADEOUT);
		// else self.nextthink = time + ad_MISCBOOK_LOOPADVANCE;
	}
	else
	{
		t1 = QF (QCPP_ADDRESS (self, fld::nextthink, 532704));
		QCPP_STOREP (QI (t1), QI (G->time + 0.00999999978f));
		// if ((!self.enemy.ad_cshift_upd) && ((self.enemy.items & ad_ALL_ITARTIFACTS) == 0)) {
	}
	t0 = !E (self->enemy)->ad_cshift_upd;
	if (QI (t0))
	{
		t1 = (float)((int)E (self->enemy)->items & (int)qk::ad_ALL_ITARTIFACTS) == 0.0f;
	}
	if (t0 && t1)
	{
		// if (VR_AD_Tint(self.enemy, '0 0 0', self.lip, 0)) return;
		t0 = qc::VR_AD_Tint (self->enemy, glm::vec3 (0.0f, 0.0f, 0.0f), self->lip, 0.0f) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// stuffcmd(self.enemy, "v_cshift 0 0 0 ");
		qc::stuffcmd (self->enemy, qstr::v_cshift_0_0_0);
		// stuffcmd(self.enemy, ftos(self.lip));
		qc::stuffcmd (self->enemy, game::Str (QI (bi::ftos (self->lip).bits ())));
		// stuffcmd(self.enemy, "\n");
		qc::stuffcmd (self->enemy, qstr::nl);
	}
	// };
}

// ad/ad_misc_textbook.qc:215
void ad_info_book_fadesetup (Ent self, float ad_fadedir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_fadesetup);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// if (ad_fadedir > 0 && self.ad_attachment.lip == ad_MISCBOOK_FADEOUT) return;
		t0 = ad_fadedir > 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (self->ad_attachment)->lip == qk::ad_MISCBOOK_FADEOUT);
		}
		if (t0 && QF (t1))
		{
			return;
		}
		// if (ad_fadedir < 0 && self.ad_attachment.lip == 0) return;
		t0 = ad_fadedir < 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (self->ad_attachment)->lip == 0.0f);
		}
		if (t0 && QF (t1))
		{
			return;
		}
		// self.ad_attachment.enemy = self.enemy;
		self->ad_attachment.set (&qfields::enemy, self->enemy);
		// self.ad_attachment.height = ad_fadedir;
		self->ad_attachment.set (&qfields::height, ad_fadedir);
		// self.ad_attachment.think = ad_info_book_fade;
		self->ad_attachment.set (&qfields::think, G->ad_info_book_fade);
		// self.ad_attachment.nextthink = time + ad_MISCBOOK_LOOPADVANCE;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.00999999978f);
		// self.ad_attachment.ltime = self.ad_attachment.nextthink;
		self->ad_attachment.set (&qfields::ltime, E (self->ad_attachment)->nextthink);
	}
	// };
}

// ad/ad_misc_textbook.qc:235
void ad_info_book_displaystory ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_displaystory);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.spawnflags & ad_MISCBOOK_STORY) {
	if ((float)((int)self->spawnflags & (int)qk::ad_MISCBOOK_STORY) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISCBOOK_STORY);
		t0 = self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_MISCBOOK_STORY);
		t1 = QF (QCPP_ADDRESS (G->self, fld::spawnflags, 532787));
		QCPP_STOREP (QI (t1), QI (t0));
		// if (self.ad_attachment.ad_estate == ad_ESTATE_OFF) {
		if (E (self->ad_attachment)->ad_estate == qk::ad_ESTATE_OFF)
		{
			// self.message = "Story controller broken!\n\n";
			self.set (&qfields::message, qstr::story_controller_broken_nl_nl);
			// else {
			// self.message = self.ad_attachment.ad_oldenemy.message;
		}
		else
		{
			self.set (&qfields::message, E (E (self->ad_attachment)->ad_oldenemy)->message);
			// self.ad_message2 = self.ad_attachment.ad_oldenemy.ad_message2;
			self.set (&qfields::ad_message2, E (E (self->ad_attachment)->ad_oldenemy)->ad_message2);
			// self.ad_message3 = self.ad_attachment.ad_oldenemy.ad_message3;
			self.set (&qfields::ad_message3, E (E (self->ad_attachment)->ad_oldenemy)->ad_message3);
			// self.ad_message4 = self.ad_attachment.ad_oldenemy.ad_message4;
			t1 = QF (QCPP_ADDRESS (G->self, fld::ad_message4, 532814));
			QCPP_STOREP (QI (t1), E (E (self->ad_attachment)->ad_oldenemy)->ad_message4);
			// if (self.ad_message3 != "" && self.ad_message4 != "") self.cnt = 2;
		}
		t0 = QCPP_SNE (self->ad_message3, qstr::empty);
		if (QI (t0))
		{
			t1 = QCPP_SNE (self->ad_message4, qstr::empty);
		}
		if (t0 && t1)
		{
			self.set (&qfields::cnt, 2.0f);
			// else if (self.ad_message3 != "") self.cnt = 1;
		}
		else if (QI (QCPP_SNE (self->ad_message3, qstr::empty)))
		{
			self.set (&qfields::cnt, 1.0f);
			// else self.cnt = 0;
		}
		else
		{
			self.set (&qfields::cnt, 0.0f);
			// if (self.ad_attachment.height < self.ad_attachment.count) {
		}
		if (E (self->ad_attachment)->height < E (self->ad_attachment)->count)
		{
			// self.ad_attachment.count = self.ad_attachment.count + 1;
			self->ad_attachment.set (&qfields::count, E (self->ad_attachment)->count + 1.0f);
			// self.ad_attachment.ad_oldenemy = self.ad_attachment.ad_oldenemy.ad_oldenemy;
			self->ad_attachment.set (&qfields::ad_oldenemy, E (E (self->ad_attachment)->ad_oldenemy)->ad_oldenemy);
		}
		// self.enemy.ad_suppressCenterPrint = ad_TRUE;
	}
	self->enemy.set (&qfields::ad_suppressCenterPrint, 1.0f);
	// if (self.cnt == 1) ad_centerprint_msg3(self.enemy, self.message, self.ad_message2, self.ad_message3);
	if (self->cnt == 1.0f)
	{
		bi::ad_centerprint_msg3 (self->enemy, self->message, self->ad_message2, self->ad_message3);
		// else if (self.cnt == 2) ad_centerprint_msg4(self.enemy, self.message, self.ad_message2, self.ad_message3, self.ad_message4);
	}
	else if (self->cnt == 2.0f)
	{
		bi::ad_centerprint_msg4 (self->enemy.bits (),
		                         self->message.bits (),
		                         self->ad_message2.bits (),
		                         self->ad_message3.bits (),
		                         self->ad_message4.bits ());
		// else ad_centerprint_msg(self.enemy, self.message, self.ad_message2);
	}
	else
	{
		bi::ad_centerprint_msg (self->enemy.bits (), self->message.bits (), self->ad_message2.bits ());
		// if (self.target != "") {
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// ad_trigger_strs(self.target, self.enemy);
		qc::ad_trigger_strs (self->target, self->enemy);
		// self.target = "";
		self.set (&qfields::target, qstr::empty);
	}
	// };
}

// ad/ad_misc_textbook.qc:282
void ad_info_book_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_touch);
	const Ent self = game::self ();
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ad_book_yaw, ad_book_angle1, ad_book_angle2, ad_play_yaw, ad_play_angle;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	// if (other.health < 1) return;
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	// if (other.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E (G->other)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		return;
	}
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// if (self.spawnflags & ad_MISCBOOK_ANGLEONLY) {
	if ((float)((int)self->spawnflags & (int)qk::ad_MISCBOOK_ANGLEONLY) != 0.0f)
	{
		// ad_play_angle = ad_anglemod(self.enemy.v_angle_y+360);
		ad_play_angle = qc::ad_anglemod (E (self->enemy)->v_angle.y + 360.0f);
		// ad_book_yaw = fabs(self.v_angle_y - self.v_angle_x);
		ad_book_yaw = qbi::fabs (self->v_angle.y - self->v_angle.x);
		// ad_book_angle1 = ad_anglemod(self.angles_y + 180 + (360-ad_book_yaw));
		ad_book_angle1 = qc::ad_anglemod ((self->angles.y + 180.0f) + (360.0f - ad_book_yaw));
		// ad_book_angle2 = ad_anglemod(self.angles_y + 180 + ad_book_yaw);
		ad_book_angle2 = qc::ad_anglemod ((self->angles.y + 180.0f) + ad_book_yaw);
		// if (ad_play_angle < ad_book_angle1 || ad_play_angle > ad_book_angle2) return;
		t1 = ad_play_angle > ad_book_angle2;
		if ((ad_play_angle < ad_book_angle1) || t1)
		{
			return;
		}
		// ad_play_yaw = vectoyaw(self.origin - self.enemy.origin);
	}
	ad_play_yaw = bi::vectoyaw (self->origin - E (self->enemy)->origin);
	// ad_play_angle = ad_anglemod((self.enemy.v_angle_y - ad_play_yaw) + 45);
	ad_play_angle = qc::ad_anglemod ((E (self->enemy)->v_angle.y - ad_play_yaw) + 45.0f);
	// if (ad_play_angle > self.v_angle_x && ad_play_angle < self.v_angle_y) {
	if (ad_play_angle > self->v_angle.x && ad_play_angle < self->v_angle.y)
	{
		// if (self.state == ad_MISCBOOK_CLOSED) {
		if (self->state == qk::ad_MISCBOOK_CLOSED)
		{
			// self.wait = time + 1.3;
			self.set (&qfields::wait, G->time + 1.29999995f);
			// ad_book_opening1();
			game::playFrame (G->ad_book_opening1, self);
			// };
			return;
		}
		// else if (self.state == ad_MISCBOOK_STAYOPEN) {
		if (self->state == qk::ad_MISCBOOK_STAYOPEN)
		{
			// ad_info_book_fadesetup(1);
			qc::ad_info_book_fadesetup (self, 1.0f);
			// self.wait = time + 0.3;
			self.set (&qfields::wait, G->time + 0.300000012f);
			// self.ad_attack_finished = time + 0.2;
			self.set (&qfields::ad_attack_finished, G->time + 0.200000003f);
			// ad_book_open1();
			game::playFrame (G->ad_book_open1, self);
			// };
			return;
		}
		// else if (self.state == ad_MISCBOOK_OPEN && self.ad_pain_finished == ad_FALSE) {
		if (self->state == qk::ad_MISCBOOK_OPEN && self->ad_pain_finished == 0.0f)
		{
			// self.ad_pain_finished = ad_TRUE;
			self.set (&qfields::ad_pain_finished, 1.0f);
			// ad_info_book_fadesetup(1);
			qc::ad_info_book_fadesetup (self, 1.0f);
			// self.wait = time + 0.3;
			self.set (&qfields::wait, G->time + 0.300000012f);
			// self.ad_attack_finished = time + 0.2;
			self.set (&qfields::ad_attack_finished, G->time + 0.200000003f);
			// if (self.ad_part_emitter) ad_misc_particle_update(self.ad_part_emitter, ad_PARTICLE_STYLE_OPENBOOK);
			if (self->ad_part_emitter)
			{
				qc::ad_misc_particle_update (self->ad_part_emitter, qk::ad_PARTICLE_STYLE_OPENBOOK);
			}
			// ad_info_book_displaystory();
			qc::ad_info_book_displaystory ();
			// };
			return;
		}
		// else if (self.state == ad_MISCBOOK_OPEN) {
		if (self->state == qk::ad_MISCBOOK_OPEN)
		{
			// ad_info_book_fadesetup(1);
			qc::ad_info_book_fadesetup (self, 1.0f);
			// self.wait = time + 0.3;
			self.set (&qfields::wait, G->time + 0.300000012f);
			// if (self.ad_attack_finished < time) {
			if (self->ad_attack_finished < G->time)
			{
				// self.ad_attack_finished = time + 0.2;
				self.set (&qfields::ad_attack_finished, G->time + 0.200000003f);
				// ad_info_book_displaystory();
				qc::ad_info_book_displaystory ();
			}
			// };
		}
	}
}

// ad/ad_misc_textbook.qc:352
void ad_info_book_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_on);
	int t0, t1;
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// if ( !(self.spawnflags & ad_MISCBOOK_NOMODEL) ) {
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_MISCBOOK_NOMODEL)))
	{
		// setmodel (self, self.mdl);
		bi::setmodel (self, self->mdl);
		// self.skin = self.ad_exactskin;
		self.set (&qfields::skin, self->ad_exactskin);
	}
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_on (self->ad_part_emitter);
	}
	// self.touch = ad_info_book_touch;
	self.set (&qfields::touch, G->ad_info_book_touch);
	// setsize (self, self.pos1, self.pos2);
	bi::setsize (self, self->pos1, self->pos2);
	// if ( !(self.spawnflags & ad_MISCBOOK_NOMODEL) ) {
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_MISCBOOK_NOMODEL)))
	{
		// if (self.ad_attachment2) {
		if (self->ad_attachment2)
		{
			// if (self.spawnflags & ad_MISCBOOK_COLLISION) self.ad_attachment2.solid = ad_SOLID_BBOX;
			if ((float)((int)self->spawnflags & (int)qk::ad_MISCBOOK_COLLISION) != 0.0f)
			{
				self->ad_attachment2.set (&qfields::solid, qk::SOLID_BBOX);
				// else self.ad_attachment2.solid = ad_SOLID_NOT;
			}
			else
			{
				self->ad_attachment2.set (&qfields::solid, 0.0f);
				// setmodel (self.ad_attachment2, self.noise1);
			}
			bi::setmodel (self->ad_attachment2, self->noise1);
		}
		// self.ad_search_time = time + 5 + (random()*5); // delay idle animation
		t0 = QI (G->time + 5.0f);
		t1 = QI (qbi::random () * 5.0f);
		t0 = QI (QF (t0) + QF (t1));
		self.set (&qfields::ad_search_time, QF (t0));
		// if (self.state == ad_MISCBOOK_CLOSED) ad_book_closed1();
		if (self->state == qk::ad_MISCBOOK_CLOSED)
		{
			game::playFrame (G->ad_book_closed1, self);
			// };
			return;
		}
		// else ad_book_stayopen1();
		game::playFrame (G->ad_book_stayopen1, self);
	}
	// };
}

// ad/ad_misc_textbook.qc:387
void ad_info_book_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_off);
	int t0, t1;
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	bi::setmodel (self, qstr::empty);
	// self.touch = self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	self.set (&qfields::touch, G->ad_SUB_Null);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// if (self.ad_attachment.lip != 0) {
		if (E (self->ad_attachment)->lip != 0.0f)
		{
			// self.ad_attachment.lip = 0;
			t1 = QCPP_ADDRESS (self->ad_attachment, fld::lip, 533098);
			QCPP_STOREP (t1, I (616));
			// if ((!self.enemy.ad_cshift_upd) && ((self.enemy.items & ad_ALL_ITARTIFACTS) == 0)) {
			t0 = QI (!E (self->enemy)->ad_cshift_upd);
			if (t0)
			{
				t1 = QI ((float)((int)E (self->enemy)->items & (int)qk::ad_ALL_ITARTIFACTS) == 0.0f);
			}
			if (QF (t0) && QF (t1))
			{
				// VR_AD_Tint(self.enemy, '0 0 0', 0, 0);
				qc::VR_AD_Tint (self->enemy, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 0.0f);
			}
			// if (self.ad_attachment2) {
		}
	}
	if (self->ad_attachment2)
	{
		// setmodel(self.ad_attachment2, "");
		bi::setmodel (self->ad_attachment2, qstr::empty);
		// self.ad_attachment2.solid = ad_SOLID_NOT;
		self->ad_attachment2.set (&qfields::solid, 0.0f);
	}
	// };
}

// ad/ad_misc_textbook.qc:414
void ad_info_book_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_setup);
	int t0, t1;
	// self.ad_attachment = spawn();
	game::self ().set (&qfields::ad_attachment, bi::spawn ());
	// self.ad_attachment.owner = self;
	Ent (E (G->self)->ad_attachment).set (&qfields::owner, G->self);
	// self.ad_attachment.ad_classtype = ad_CT_CONTROL;
	Ent (E (G->self)->ad_attachment).set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	t1 = QCPP_ADDRESS (E (G->self)->ad_attachment, fld::movetype, 533134);
	QCPP_STOREP (t1, I (616));
	// setorigin(self.ad_attachment,self.origin + '0 0 32');
	bi::setorigin (E (G->self)->ad_attachment, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 32.0f));
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (E (G->self)->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// if (self.mdl != "" && self.noise1 != "") {
	t0 = QI (QCPP_SNE (E (G->self)->mdl, qstr::empty));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (G->self)->noise1, qstr::empty));
	}
	if (QF (t0) && QF (t1))
	{
		// self.ad_attachment2 = spawn();
		game::self ().set (&qfields::ad_attachment2, bi::spawn ());
		// self.ad_attachment2.owner = self;
		Ent (E (G->self)->ad_attachment2).set (&qfields::owner, G->self);
		// self.ad_attachment2.ad_classtype = ad_CT_MISCMODEL;
		Ent (E (G->self)->ad_attachment2).set (&qfields::ad_classtype, qk::ad_CT_MISCMODEL);
		// self.ad_attachment2.movetype = ad_MOVETYPE_NONE;
		Ent (E (G->self)->ad_attachment2).set (&qfields::movetype, 0.0f);
		// traceline (self.origin, self.origin + '0 0 -512', ad_TRUE, self);
		bi::traceline (E (G->self)->origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, -512.0f), 1.0f, G->self);
		// self.origin = trace_endpos + '0 0 32';
		game::self ().set (&qfields::origin, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 32.0f));
		// setorigin(self.ad_attachment2, self.origin);
		bi::setorigin (E (G->self)->ad_attachment2, E (G->self)->origin);
		// self.ad_attachment2.angles = self.angles;
		t1 = QCPP_ADDRESS (E (G->self)->ad_attachment2, fld::angles, 533179);
		QCPP_STOREPV3 (t1, E (G->self)->angles);
		// if (self.spawnflags & ad_MISCBOOK_PLINTH2) self.origin = self.origin + '0 0 4';
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISCBOOK_PLINTH2) != 0.0f)
		{
			game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 4.0f));
		}
		// if (self.ad_randomskin > 1)
	}
	if (E (G->self)->ad_randomskin > 1.0f)
	{
		// self.ad_exactskin = rint(random()*(self.ad_randomskin-1));
		F (OFS_RETURN) = qbi::random ();
		F (OFS_RETURN) = qbi::rint (F (OFS_RETURN) * (E (G->self)->ad_randomskin + -1.0f));
		game::self ().set (&qfields::ad_exactskin, F (OFS_RETURN));
	}
	// if (self.ad_exactskin < 1) self.ad_exactskin = 0;
	if (E (G->self)->ad_exactskin < 1.0f)
	{
		game::self ().set (&qfields::ad_exactskin, 0.0f);
	}
	// if (self.ad_exactskin >= 6) self.style = ad_MISCBOOK_RED;
	if (E (G->self)->ad_exactskin >= 6.0f)
	{
		game::self ().set (&qfields::style, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// else if (self.ad_exactskin >= 4) self.style = ad_MISCBOOK_BLUE;
	}
	else if (E (G->self)->ad_exactskin >= 4.0f)
	{
		game::self ().set (&qfields::style, qk::ad_MISCBOOK_BLUE);
		// else self.style = ad_MISCBOOK_GREEN;
	}
	else
	{
		game::self ().set (&qfields::style, qk::ad_MISCBOOK_GREEN);
		// if (ad_CheckZeroVector(self.v_angle)) self.v_angle = '30 60 0';
	}
	t0 = QI (qc::ad_CheckZeroVector (E (G->self)->v_angle) != 0.0f);
	if (t0)
	{
		game::self ().set (&qfields::v_angle, glm::vec3 (30.0f, 60.0f, 0.0f));
	}
	// if (self.angles_y == 0) self.angles_y = 360;
	if (E (G->self)->angles.y == 0.0f)
	{
		QSETF (G->self, fld::angles_y, 533227, 360.0f);
	}
	// if (self.spawnflags & ad_MISCBOOK_STORY) {
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISCBOOK_STORY) != 0.0f)
	{
		// self.message = "Waiting for story!";
		game::self ().set (&qfields::message, qstr::waiting_for_story);
		// self.ad_message2 = "";
		game::self ().set (&qfields::ad_message2, qstr::empty);
		// self.ad_message3 = ""; self.ad_message4 = "";
		game::self ().set (&qfields::ad_message3, qstr::empty);
		game::self ().set (&qfields::ad_message4, qstr::empty);
		// self.cnt = 0;
		game::self ().set (&qfields::cnt, 0.0f);
		// self.ad_attachment = find(world, targetname, self.ad_target2);
		game::self ().set (&qfields::ad_attachment, bi::find (G->world, fld::targetname, E (G->self)->ad_target2));
		// if (!self.ad_attachment || self.ad_attachment.ad_classtype != ad_CT_STORYCONTROL)
		t0 = QI (QCPP_ENOT (E (G->self)->ad_attachment));
		if (!t0)
		{
			t1 = QI (E (E (G->self)->ad_attachment)->ad_classtype != qk::ad_CT_STORYCONTROL);
		}
		if (!(QF (t0) || QF (t1)))
			goto s533294;
		// dprint("\b[STORYBOOK]\b Missing controller!\n");
		bi::dprint (qstr::missing_controller_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
	// if (self.message == "") self.message = "\b--[ Dark Elder Magic ]--\b\n\n";
	if (QCPP_SEQ (E (G->self)->message, qstr::empty))
	{
		game::self ().set (&qfields::message, qstr::nl_nl);
	}
	// if (self.ad_message2 == "") self.ad_message2 = "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types o
	if (QCPP_SEQ (E (G->self)->ad_message2, qstr::empty))
	{
		game::self ().set (&qfields::ad_message2, qstr::despite_the_awful_might_of_the);
	}
	// if (self.ad_message3 != "" && self.ad_message4 != "") self.cnt = 2;
	t0 = QI (QCPP_SNE (E (G->self)->ad_message3, qstr::empty));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (G->self)->ad_message4, qstr::empty));
	}
	if (QF (t0) && QF (t1))
	{
		game::self ().set (&qfields::cnt, 2.0f);
		// else if (self.ad_message3 != "") self.cnt = 1;
	}
	else if (QI (QCPP_SNE (E (G->self)->ad_message3, qstr::empty)))
	{
		game::self ().set (&qfields::cnt, 1.0f);
		// else self.cnt = 0;
	}
	else
	{
		game::self ().set (&qfields::cnt, 0.0f);
		// if ( !(self.spawnflags & ad_MISCBOOK_NOMODEL) ) {
	}
s533294:
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISCBOOK_NOMODEL)))
	{
		// self.ad_part_active = ad_PARTICLE_STYLE_BOOK;
		game::self ().set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_BOOK);
		// if (self.spawnflags & ad_ENT_STARTOFF) self.count = ad_PARTICLE_START_OFF;
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
		{
			game::self ().set (&qfields::count, qk::ad_PARTICLE_START_OFF);
			// else self.count = ad_PARTICLE_START_ON;
		}
		else
		{
			game::self ().set (&qfields::count, qk::ad_PARTICLE_START_ON);
			// if (ad_query_configflag(ad_SVR_PARTICLES) == ad_SVR_PARTICLES) {
		}
		F (OFS_RETURN) = qc::ad_query_configflag (qk::ad_SVR_PARTICLES);
		if (F (OFS_RETURN) == qk::ad_SVR_PARTICLES)
		{
			// if (!(self.spawnflags & ad_MISCBOOK_NOEFFECTS) && self.ad_part_active > 0)
			t0 = QI (!(float)((int)E (G->self)->spawnflags & (int)qk::ad_MISCBOOK_NOEFFECTS));
			if (t0)
			{
				t1 = QI (E (G->self)->ad_part_active > 0.0f);
			}
			if (QF (t0) && QF (t1))
			{
				// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, self.count);
				I (OFS_RETURN) = qc::ad_spawn_pemitter (G->self, G->self, E (G->self)->ad_part_active, E (G->self)->count)
				                     .ofs ();
				game::self ().set (&qfields::ad_part_emitter, Ent (I (OFS_RETURN)));
			}
			// if (self.targetname != "") self.use = ad_entity_state_use;
		}
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_info_book_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_info_book_on);
	// self.ad_estate_off = ad_info_book_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_info_book_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// };
}

// ad/ad_misc_textbook.qc:533
void ad_misc_textbook (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_textbook);
	float t1;
	int t0;
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.ad_classtype = ad_CT_STORYBOOK;
	self.set (&qfields::ad_classtype, qk::ad_CT_STORYBOOK);
	// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '-48 -48 -32';
	t0 = QI (qc::ad_CheckZeroVector (self->pos1) != 0.0f);
	if (t0)
	{
		self.set (&qfields::pos1, glm::vec3 (-48.0f, -48.0f, -32.0f));
	}
	// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '48 48 32';
	t0 = QI (qc::ad_CheckZeroVector (self->pos2) != 0.0f);
	if (t0)
	{
		self.set (&qfields::pos2, glm::vec3 (48.0f, 48.0f, 32.0f));
	}
	// self.takedamage = ad_DAMAGE_NO; // No damage from anything
	self.set (&qfields::takedamage, 0.0f);
	// if (self.spawnflags & ad_MISCBOOK_NOMODEL) {
	if ((float)((int)self->spawnflags & (int)qk::ad_MISCBOOK_NOMODEL) != 0.0f)
	{
		// self.mdl = "";
		self.set (&qfields::mdl, qstr::empty);
		// self.state = ad_MISCBOOK_STAYOPEN; // no book animation
		self.set (&qfields::state, qk::ad_MISCBOOK_STAYOPEN);
		// self.ad_pain_finished = ad_TRUE;  // No read delay
		self.set (&qfields::ad_pain_finished, 1.0f);
		// else {
		// self.state = ad_MISCBOOK_CLOSED; // Current state
	}
	else
	{
		self.set (&qfields::state, qk::ad_MISCBOOK_CLOSED);
		// self.ad_pain_finished = ad_FALSE;  // Book not read yet
		self.set (&qfields::ad_pain_finished, 0.0f);
		// self.mdl = "progs/misc_textbook.mdl";
		self.set (&qfields::mdl, qstr::progs_misc_textbook_mdl);
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// self.noise1 = "";
		self.set (&qfields::noise1, qstr::empty);
		// if (self.spawnflags & ad_MISCBOOK_PLINTH1) {
		if ((float)((int)self->spawnflags & (int)qk::ad_MISCBOOK_PLINTH1) != 0.0f)
		{
			// self.noise1 = "progs/misc_plinth1.mdl";
			self.set (&qfields::noise1, qstr::progs_misc_plinth1_mdl);
			// precache_model(self.noise1);
			bi::precache_model (self->noise1);
			// else if (self.spawnflags & ad_MISCBOOK_PLINTH2) {
		}
		else if ((float)((int)self->spawnflags & (int)qk::ad_MISCBOOK_PLINTH2) != 0.0f)
		{
			// self.noise1 = "progs/misc_plinth2.mdl";
			self.set (&qfields::noise1, qstr::progs_misc_plinth2_mdl);
			// precache_model(self.noise1);
			bi::precache_model (self->noise1);
		}
		// self.nextthink = time + 0.1 + random()*0.4;
	}
	t0 = QI (G->time + 0.100000001f);
	t1 = qbi::random () * 0.400000006f;
	t0 = QI (QF (t0) + t1);
	self.set (&qfields::nextthink, QF (t0));
	// self.think = ad_info_book_setup;
	self.set (&qfields::think, G->ad_info_book_setup);
	// };
}

// ad/ad_misc_textbook.qc:597
void ad_info_bookcont_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_bookcont_setup);
	int ad_storychap, ad_prevchap;
	// ad_storychap = find(world, targetname, self.target);
	ad_storychap = bi::find (G->world, fld::targetname, self->target).ofs ();
	// if (!ad_storychap) {
	if (!ad_storychap)
	{
		// dprint("\b[STORYCTRL]\b Missing start chapter!\n");
		bi::dprint (qstr::missing_start_chapter_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		// return;
		return;
	}
	// if (ad_storychap.ad_classtype != ad_CT_STORYCHAPTER) {
	if (E (ad_storychap)->ad_classtype != qk::ad_CT_STORYCHAPTER)
	{
		// dprint("\b[STORYCTRL]\b First chapter wrong entity!\n");
		bi::dprint (qstr::first_chapter_wrong_entity_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		// return;
		return;
	}
	// ad_prevchap = self; // Start controller at chapter 1
	ad_prevchap = self.ofs ();
	// self.count = 0;  // Total chapters in story
	self.set (&qfields::count, 0.0f);
	// self.height = 1; // Current chapter in story
	self.set (&qfields::height, 1.0f);
	// while (ad_storychap) {
	for (;;)
	{
		frame.loop ();
		if (!ad_storychap)
			break;
		// ad_spawn_marker(ad_storychap.origin, ad_SPNMARK_BLUE);
		qc::ad_spawn_marker (E (ad_storychap)->origin, qk::ad_SPNMARK_BLUE);
		// ad_prevchap.ad_oldenemy = ad_storychap;
		Ent (ad_prevchap).set (&qfields::ad_oldenemy, Ent (ad_storychap));
		// ad_prevchap = ad_storychap;
		ad_prevchap = ad_storychap;
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
		// if (ad_prevchap.target == "") ad_storychap = world;
		if (QCPP_SEQ (E (ad_prevchap)->target, qstr::empty))
		{
			ad_storychap = G->world.ofs ();
			// else ad_storychap = find(world, targetname, ad_prevchap.target);
			continue;
		}
		ad_storychap = bi::find (G->world, fld::targetname, E (ad_prevchap)->target).ofs ();
	}
	// }
	// ad_prevchap.ad_oldenemy = ad_prevchap;
	Ent (ad_prevchap).set (&qfields::ad_oldenemy, Ent (ad_prevchap));
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// ad_spawn_marker(self.origin, ad_SPNMARK_GREEN);
	qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_GREEN);
	// dprint("\b[STORYCTRL]\b Chapters found (");
	// dprint(ftos(self.count));
	// dprint(")\n");
	game::dprint (qstr::chapters_found, self->count, qstr::nl_2);
	// };
}

// ad/ad_misc_textbook.qc:649
void ad_misc_textstoryctrl (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_textstoryctrl);
	int t0;
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.ad_classtype = ad_CT_STORYCONTROL;
	self.set (&qfields::ad_classtype, qk::ad_CT_STORYCONTROL);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// if (self.target == "") {
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		// dprint("\b[STORYCTRL]\b Missing story start!\n");
		bi::dprint (qstr::missing_story_start_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		// return;
		return;
	}
	// self.nextthink = time + 1 + random();
	t0 = QI (G->time + 1.0f);
	t0 = QI (QF (t0) + qbi::random ());
	self.set (&qfields::nextthink, QF (t0));
	// self.think = ad_info_bookcont_setup;
	self.set (&qfields::think, G->ad_info_bookcont_setup);
	// };
}

// ad/ad_misc_textbook.qc:669
void ad_misc_textstory (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_textstory);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.ad_classtype = ad_CT_STORYCHAPTER;
	self.set (&qfields::ad_classtype, qk::ad_CT_STORYCHAPTER);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_misc_textbook[] = {
	// ad/ad_misc_textbook.qc:49
	{fnum::ad_book_idleb1, 10, fnum::ad_book_idleb2}, // $idleb1
	{fnum::ad_book_idleb2, 11, fnum::ad_book_idleb3}, // $idleb2
	{fnum::ad_book_idleb3, 12, fnum::ad_book_idleb4}, // $idleb3
	{fnum::ad_book_idleb4, 13, fnum::ad_book_idleb5}, // $idleb4
	{fnum::ad_book_idleb5, 14, fnum::ad_book_idleb6}, // $idleb5
	{fnum::ad_book_idleb6, 15, fnum::ad_book_idleb7}, // $idleb6
	{fnum::ad_book_idleb7, 16, fnum::ad_book_idleb8}, // $idleb7
	{fnum::ad_book_idleb8, 17, fnum::ad_book_idleb9}, // $idleb8
	{fnum::ad_book_idleb9, 18, fnum::ad_book_idleb10}, // $idleb9
	{fnum::ad_book_idleb10, 19, fnum::ad_book_idleb11}, // $idleb10
	{fnum::ad_book_idleb11, 20, fnum::ad_book_idleb12}, // $idleb11
	{fnum::ad_book_idleb12, 21, fnum::ad_book_idleb13}, // $idleb12
	{fnum::ad_book_idleb13, 22, fnum::ad_book_idleb14}, // $idleb13
	{fnum::ad_book_idleb14, 23, fnum::ad_book_idleb15}, // $idleb14
	{fnum::ad_book_idleb15, 24, fnum::ad_book_idleb16}, // $idleb15
	{fnum::ad_book_idleb16, 25, fnum::ad_book_idleb17}, // $idleb16
	{fnum::ad_book_idleb17, 26, fnum::ad_book_idleb18}, // $idleb17
	{fnum::ad_book_idleb18, 27, fnum::ad_book_idleb19}, // $idleb18
	{fnum::ad_book_idleb19, 28, fnum::ad_book_idleb20}, // $idleb19
	{fnum::ad_book_idleb20, 29, fnum::ad_book_closed1}, // $idleb20

	// ad/ad_misc_textbook.qc:73
	{fnum::ad_book_idlec1, 30, fnum::ad_book_idlec2}, // $idlec1
	{fnum::ad_book_idlec2, 31, fnum::ad_book_idlec3}, // $idlec2
	{fnum::ad_book_idlec3, 32, fnum::ad_book_idlec4}, // $idlec3
	{fnum::ad_book_idlec4, 33, fnum::ad_book_idlec5}, // $idlec4
	{fnum::ad_book_idlec5, 34, fnum::ad_book_idlec6}, // $idlec5
	{fnum::ad_book_idlec6, 35, fnum::ad_book_idlec7}, // $idlec6
	{fnum::ad_book_idlec7, 36, fnum::ad_book_idlec8}, // $idlec7
	{fnum::ad_book_idlec8, 37, fnum::ad_book_idlec9}, // $idlec8
	{fnum::ad_book_idlec9, 38, fnum::ad_book_idlec10}, // $idlec9
	{fnum::ad_book_idlec10, 39, fnum::ad_book_idlec11}, // $idlec10
	{fnum::ad_book_idlec11, 40, fnum::ad_book_idlec12}, // $idlec11
	{fnum::ad_book_idlec12, 41, fnum::ad_book_idlec13}, // $idlec12
	{fnum::ad_book_idlec13, 42, fnum::ad_book_idlec14}, // $idlec13
	{fnum::ad_book_idlec14, 43, fnum::ad_book_idlec15}, // $idlec14
	{fnum::ad_book_idlec15, 44, fnum::ad_book_idlec16}, // $idlec15
	{fnum::ad_book_idlec16, 45, fnum::ad_book_idlec17}, // $idlec16
	{fnum::ad_book_idlec17, 46, fnum::ad_book_idlec18}, // $idlec17
	{fnum::ad_book_idlec18, 47, fnum::ad_book_idlec19}, // $idlec18
	{fnum::ad_book_idlec19, 48, fnum::ad_book_idlec20}, // $idlec19
	{fnum::ad_book_idlec20, 49, fnum::ad_book_closed1}, // $idlec20

	// ad/ad_misc_textbook.qc:97
	{fnum::ad_book_closed1, 0, fnum::ad_book_closed2, ad_book_closed1_act}, // $closed1
	{fnum::ad_book_closed2, 1, fnum::ad_book_closed3}, // $closed2
	{fnum::ad_book_closed3, 2, fnum::ad_book_closed4}, // $closed3
	{fnum::ad_book_closed4, 3, fnum::ad_book_closed5}, // $closed4
	{fnum::ad_book_closed5, 4, fnum::ad_book_closed6}, // $closed5
	{fnum::ad_book_closed6, 5, fnum::ad_book_closed7}, // $closed6
	{fnum::ad_book_closed7, 6, fnum::ad_book_closed8}, // $closed7
	{fnum::ad_book_closed8, 7, fnum::ad_book_closed9}, // $closed8
	{fnum::ad_book_closed9, 8, fnum::ad_book_closed10}, // $closed9
	{fnum::ad_book_closed10, 9, fnum::ad_book_closed1}, // $closed10

	// ad/ad_misc_textbook.qc:118
	{fnum::ad_book_closing1, 59, fnum::ad_book_closing2, ad_book_closing1_act}, // $opening10
	{fnum::ad_book_closing2, 58, fnum::ad_book_closing3}, // $opening9
	{fnum::ad_book_closing3, 57, fnum::ad_book_closing4}, // $opening8
	{fnum::ad_book_closing4, 56, fnum::ad_book_closing5}, // $opening7
	{fnum::ad_book_closing5, 55, fnum::ad_book_closing6}, // $opening6
	{fnum::ad_book_closing6, 54, fnum::ad_book_closing7}, // $opening5
	{fnum::ad_book_closing7, 53, fnum::ad_book_closing8}, // $opening4
	{fnum::ad_book_closing8, 52, fnum::ad_book_closing9}, // $opening3
	{fnum::ad_book_closing9, 51, fnum::ad_book_closing10}, // $opening2
	{fnum::ad_book_closing10, 50, fnum::ad_book_closed1}, // $opening1

	// ad/ad_misc_textbook.qc:136
	{fnum::ad_book_stayopen1, 60, fnum::ad_book_stayopen2, [] (Ent self) { self.set (&qfields::state, qk::ad_MISCBOOK_STAYOPEN); }}, // $open1
	{fnum::ad_book_stayopen2, 61, fnum::ad_book_stayopen3}, // $open2
	{fnum::ad_book_stayopen3, 62, fnum::ad_book_stayopen4}, // $open3
	{fnum::ad_book_stayopen4, 63, fnum::ad_book_stayopen5}, // $open4
	{fnum::ad_book_stayopen5, 64, fnum::ad_book_stayopen6}, // $open5
	{fnum::ad_book_stayopen6, 65, fnum::ad_book_stayopen7}, // $open6
	{fnum::ad_book_stayopen7, 66, fnum::ad_book_stayopen8}, // $open7
	{fnum::ad_book_stayopen8, 67, fnum::ad_book_stayopen9}, // $open8
	{fnum::ad_book_stayopen9, 68, fnum::ad_book_stayopen10}, // $open9
	{fnum::ad_book_stayopen10, 69, fnum::ad_book_stayopen1}, // $open10

	// ad/ad_misc_textbook.qc:165
	{fnum::ad_book_open1, 60, fnum::ad_book_open2, [] (Ent self) { self.set (&qfields::state, qk::ad_MISCBOOK_OPEN); }}, // $open1
	{fnum::ad_book_open2, 61, fnum::ad_book_open3, ad_book_open2_act}, // $open2
	{fnum::ad_book_open3, 62, fnum::ad_book_open4}, // $open3
	{fnum::ad_book_open4, 63, fnum::ad_book_open5, ad_book_open4_act}, // $open4
	{fnum::ad_book_open5, 64, fnum::ad_book_open6}, // $open5
	{fnum::ad_book_open6, 65, fnum::ad_book_open7, ad_book_open6_act}, // $open6
	{fnum::ad_book_open7, 66, fnum::ad_book_open8}, // $open7
	{fnum::ad_book_open8, 67, fnum::ad_book_open9, ad_book_open8_act}, // $open8
	{fnum::ad_book_open9, 68, fnum::ad_book_open10}, // $open9
	{fnum::ad_book_open10, 69, fnum::ad_book_open1, ad_book_open10_act}, // $open10

	// ad/ad_misc_textbook.qc:179
	{fnum::ad_book_opening1, 50, fnum::ad_book_opening2, [] (Ent self) { self.set (&qfields::state, qk::ad_MISCBOOK_OPENING); }}, // $opening1
	{fnum::ad_book_opening2, 51, fnum::ad_book_opening3}, // $opening2
	{fnum::ad_book_opening3, 52, fnum::ad_book_opening4}, // $opening3
	{fnum::ad_book_opening4, 53, fnum::ad_book_opening5}, // $opening4
	{fnum::ad_book_opening5, 54, fnum::ad_book_opening6}, // $opening5
	{fnum::ad_book_opening6, 55, fnum::ad_book_opening7}, // $opening6
	{fnum::ad_book_opening7, 56, fnum::ad_book_opening8}, // $opening7
	{fnum::ad_book_opening8, 57, fnum::ad_book_opening9}, // $opening8
	{fnum::ad_book_opening9, 58, fnum::ad_book_opening10}, // $opening9
	{fnum::ad_book_opening10, 59, fnum::ad_book_open1}, // $opening10
};
// clang-format on
extern const game::FrameTable ad_misc_textbook_frames {frames_ad_misc_textbook, (int)Q_COUNTOF (frames_ad_misc_textbook)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_book_finish ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_finish (game::self ());
	QCPP_DONEG ();
}
void ad_info_book_fade ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_fade (game::self ());
	QCPP_DONEG ();
}
void ad_info_book_fadesetup ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_fadesetup (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_info_book_displaystory ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_displaystory ();
	QCPP_DONEG ();
}
void ad_info_book_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_touch ();
	QCPP_DONEG ();
}
void ad_info_book_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_on (game::self ());
	QCPP_DONEG ();
}
void ad_info_book_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_off (game::self ());
	QCPP_DONEG ();
}
void ad_info_book_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_setup ();
	QCPP_DONEG ();
}
void ad_misc_textbook ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_textbook (game::self ());
	QCPP_DONEG ();
}
void ad_info_bookcont_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_bookcont_setup (game::self ());
	QCPP_DONEG ();
}
void ad_misc_textstoryctrl ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_textstoryctrl (game::self ());
	QCPP_DONEG ();
}
void ad_misc_textstory ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_textstory (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
