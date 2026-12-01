// cu_item_keys_runes.cpp -- the game code of QuakeC's copper/cu_item_keys_runes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_item_keys_runes.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_svflags = 4308;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_key_count_silver = 22025;
constexpr int cu_key_count_gold = 22026;
constexpr int cu_key_sprint_name = 22027;
constexpr int cu_key_give_silver = 22028;
constexpr int cu_key_take_silver = 22029;
constexpr int cu_key_take_silvers = 22030;
constexpr int cu_key_give_gold = 22031;
constexpr int cu_key_take_gold = 22032;
constexpr int cu_key_take_golds = 22033;
constexpr int cu_key_touch = 22034;
constexpr int cu_key_sound = 22035;
constexpr int cu_key_setsounds = 22036;
constexpr int cu_item_key1 = 22037;
constexpr int cu_item_key2 = 22038;
constexpr int cu_sigil_touch = 22039;
constexpr int cu_item_sigil = 22040;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm gold {75750}; // " Gold "
constexpr game::StrImm key {75757}; // "Key"
constexpr game::StrImm keycard {75760}; // "Keycard"
constexpr game::StrImm left_nl {54325}; // " left\n"
constexpr game::StrImm misc_basekey_wav {53969}; // "misc/basekey.wav"
constexpr game::StrImm misc_medkey_wav {53967}; // "misc/medkey.wav"
constexpr game::StrImm misc_runekey_wav {53968}; // "misc/runekey.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm no_serverflag_or_episode_set_for {75765}; // "........ no serverflag or episode set for item_sigil"
constexpr game::StrImm progs_b_g_key_mdl {53986}; // "progs/b_g_key.mdl"
constexpr game::StrImm progs_b_s_key_mdl {53974}; // "progs/b_s_key.mdl"
constexpr game::StrImm progs_end1_mdl {53990}; // "progs/end1.mdl"
constexpr game::StrImm progs_end2_mdl {53991}; // "progs/end2.mdl"
constexpr game::StrImm progs_end3_mdl {53992}; // "progs/end3.mdl"
constexpr game::StrImm progs_end4_mdl {53993}; // "progs/end4.mdl"
constexpr game::StrImm progs_m_key_mdl {75756}; // "progs/m_key.mdl"
constexpr game::StrImm progs_r_key_mdl {75758}; // "progs/r_key.mdl"
constexpr game::StrImm runekey {75759}; // "Runekey"
constexpr game::StrImm s_left_nl {75755}; // "s left\n"
constexpr game::StrImm s_nl {75754}; // "s\n"
constexpr game::StrImm silver {75751}; // " Silver "
constexpr game::StrImm you_got_the {75752}; // "You got the"
constexpr game::StrImm you_got_the_rune {53988}; // "You got the rune!"
constexpr game::StrImm you_got_the_rune_nl_of {75761}; // "You got the rune\n of Elder Magic!"
constexpr game::StrImm you_got_the_rune_nl_of_2 {75762}; // "You got the rune\n of Hell Magic!"
constexpr game::StrImm you_got_the_rune_nl_of_3 {75763}; // "You got the rune\n of Black Magic!"
constexpr game::StrImm you_got_the_rune_nl_of_4 {75764}; // "You got the rune\n of Earth Magic!"
constexpr game::StrImm you_have {75753}; // "You have "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_item_keys_runes.qc:19
float cu_key_count_silver (Ent cu_cl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_count_silver);
	// if (!(cu_cl.items & cu_IT_KEY1))
	if (!QI ((float)((int)E (cu_cl)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_)))
	{
		// return 0;
		return 0.0f;
	}
	// return (cu_cl.worldtype & 15) + 1;
	return (float)((int)E (cu_cl)->worldtype & (int)15.0f) + 1.0f;
}

// copper/cu_item_keys_runes.qc:26
float cu_key_count_gold (Ent cu_cl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_count_gold);
	// if (!(cu_cl.items & cu_IT_KEY2))
	if (!QI ((float)((int)E (cu_cl)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_)))
	{
		// return 0;
		return 0.0f;
	}
	// return (cu_cl.worldtype & 240)/16 + 1;
	return ((float)((int)E (cu_cl)->worldtype & (int)240.0f) / 16.0f) + 1.0f;
}

// copper/cu_item_keys_runes.qc:33
void cu_key_sprint_name (Ent cu_cl, float cu_gold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_sprint_name);
	// if (cu_gold) sprint(cu_cl, " Gold ");
	if (cu_gold != 0.0f)
	{
		qc::sprint (cu_cl, qstr::gold);
		// else sprint(cu_cl, " Silver ");
	}
	else
	{
		qc::sprint (cu_cl, qstr::silver);
		// sprint(cu_cl, cu_keyType);
	}
	qc::sprint (cu_cl, G->cu_keyType);
	// }
}

// copper/cu_item_keys_runes.qc:40
float cu_key_give_silver (Ent cu_cl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_give_silver);
	// if (!(cu_cl.items & cu_IT_KEY1))
	if (!QI ((float)((int)E (cu_cl)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_)))
	{
		// sprint (cu_cl, "You got the");
		qc::sprint (cu_cl, qstr::you_got_the);
		// cu_key_sprint_name(cu_cl, cu_FALSE);
		qc::cu_key_sprint_name (cu_cl, G->cVR_OffHand);
		// sprint (cu_cl, "\n");
		qc::sprint (cu_cl, qstr::nl);
		// cu_cl.items |= cu_IT_KEY1;
		cu_cl.set (&qfields::items, (float)((int)E (cu_cl)->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if ((cu_cl.worldtype & 15) == 15)
	if ((float)((int)E (cu_cl)->worldtype & (int)15.0f) == 15.0f)
	{
		// return cu_FALSE; // we're full
		return 0.0f;
	}
	// cu_cl.worldtype += 1;
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype + 1.0f);
	// sprint (cu_cl, "You have ");
	qc::sprint (cu_cl, qstr::you_have);
	// sprint (cu_cl, ftos(cu_key_count_silver(cu_cl)));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (qc::cu_key_count_silver (cu_cl)).bits ())));
	// cu_key_sprint_name(cu_cl, cu_FALSE);
	qc::cu_key_sprint_name (cu_cl, G->cVR_OffHand);
	// sprint (cu_cl, "s\n");
	qc::sprint (cu_cl, qstr::s_nl);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_item_keys_runes.qc:64
float cu_key_take_silver (Ent cu_cl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_take_silver);
	float cu_keys;
	// if (!(cu_cl.items & cu_IT_KEY1))
	if (!QI ((float)((int)E (cu_cl)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_)))
	{
		// return cu_FALSE; // we're dry
		return 0.0f;
	}
	// if ((cu_cl.worldtype & 15) == 0)
	if ((float)((int)E (cu_cl)->worldtype & (int)15.0f) == 0.0f)
	{
		// cu_cl.items = cu_not(cu_cl.items, cu_IT_KEY1);
		cu_cl.set (&qfields::items, qc::cu_not (E (cu_cl)->items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_cl.worldtype -= 1;
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype - 1.0f);
	// float cu_keys = cu_key_count_silver(cu_cl);
	cu_keys = qc::cu_key_count_silver (cu_cl);
	// sprint (cu_cl, "You have ");
	qc::sprint (cu_cl, qstr::you_have);
	// sprint (cu_cl, ftos(cu_keys));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (cu_keys).bits ())));
	// cu_key_sprint_name(cu_cl, cu_FALSE);
	qc::cu_key_sprint_name (cu_cl, G->cVR_OffHand);
	// if (cu_keys > 1)
	if (cu_keys > 1.0f)
	{
		// sprint (cu_cl, "s left\n");
		qc::sprint (cu_cl, qstr::s_left_nl);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// sprint (cu_cl, " left\n");
	qc::sprint (cu_cl, qstr::left_nl);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_item_keys_runes.qc:91
float cu_key_take_silvers (Ent cu_cl, float cu_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_take_silvers);
	float cu_keys, t0;
	// float cu_keys = cu_key_count_silver(cu_cl);
	cu_keys = qc::cu_key_count_silver (cu_cl);
	// if (cu_keys < cu_num)
	if (cu_keys < cu_num)
	{
		// return cu_FALSE; // we're dry
		return 0.0f;
	}
	// if (cu_keys == cu_num)
	if (cu_keys == cu_num)
	{
		// cu_cl.worldtype -= cu_num - 1;
		t0 = E (cu_cl)->worldtype - (cu_num - 1.0f);
		cu_cl.set (&qfields::worldtype, t0);
		// cu_cl.items = cu_not(cu_cl.items, cu_IT_KEY1);
		cu_cl.set (&qfields::items, qc::cu_not (E (cu_cl)->items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_cl.worldtype -= cu_num;
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype - cu_num);
	// cu_keys = cu_key_count_silver(cu_cl);
	cu_keys = qc::cu_key_count_silver (cu_cl);
	// sprint (cu_cl, "You have ");
	qc::sprint (cu_cl, qstr::you_have);
	// sprint (cu_cl, ftos(cu_keys));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (cu_keys).bits ())));
	// cu_key_sprint_name(cu_cl, cu_FALSE);
	qc::cu_key_sprint_name (cu_cl, G->cVR_OffHand);
	// if (cu_keys > 1)
	if (cu_keys > 1.0f)
	{
		// sprint (cu_cl, "s left\n");
		qc::sprint (cu_cl, qstr::s_left_nl);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// sprint (cu_cl, " left\n");
	qc::sprint (cu_cl, qstr::left_nl);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_item_keys_runes.qc:118
float cu_key_give_gold (Ent cu_cl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_give_gold);
	// if (!(cu_cl.items & cu_IT_KEY2))
	if (!QI ((float)((int)E (cu_cl)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_)))
	{
		// sprint (cu_cl, "You got the");
		qc::sprint (cu_cl, qstr::you_got_the);
		// cu_key_sprint_name(cu_cl, cu_TRUE);
		qc::cu_key_sprint_name (cu_cl, G->TRUE_);
		// sprint (cu_cl, "\n");
		qc::sprint (cu_cl, qstr::nl);
		// cu_cl.items |= cu_IT_KEY2;
		cu_cl.set (&qfields::items, (float)((int)E (cu_cl)->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if ((cu_cl.worldtype & 240) == 240)
	if ((float)((int)E (cu_cl)->worldtype & (int)240.0f) == 240.0f)
	{
		// return cu_FALSE; // we're full
		return 0.0f;
	}
	// cu_cl.worldtype += 16;
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype + 16.0f);
	// sprint (cu_cl, "You have ");
	qc::sprint (cu_cl, qstr::you_have);
	// sprint (cu_cl, ftos(cu_key_count_gold(cu_cl)));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (qc::cu_key_count_gold (cu_cl)).bits ())));
	// cu_key_sprint_name(cu_cl, cu_TRUE);
	qc::cu_key_sprint_name (cu_cl, G->TRUE_);
	// sprint (cu_cl, "s\n");
	qc::sprint (cu_cl, qstr::s_nl);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_item_keys_runes.qc:142
float cu_key_take_gold (Ent cu_cl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_take_gold);
	float cu_keys;
	// if (!(cu_cl.items & cu_IT_KEY2))
	if (!QI ((float)((int)E (cu_cl)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_)))
	{
		// return cu_FALSE; // we're dry
		return 0.0f;
	}
	// if ((cu_cl.worldtype & 240) == 0)
	if ((float)((int)E (cu_cl)->worldtype & (int)240.0f) == 0.0f)
	{
		// cu_cl.items = cu_not(cu_cl.items, cu_IT_KEY2);
		cu_cl.set (&qfields::items, qc::cu_not (E (cu_cl)->items, G->QVR_VRBITS0_MAINHAND_BUSY_));
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_cl.worldtype -= 16;
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype - 16.0f);
	// float cu_keys = cu_key_count_gold(cu_cl);
	cu_keys = qc::cu_key_count_gold (cu_cl);
	// sprint (cu_cl, "You have ");
	qc::sprint (cu_cl, qstr::you_have);
	// sprint (cu_cl, ftos(cu_keys));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (cu_keys).bits ())));
	// cu_key_sprint_name(cu_cl, cu_TRUE);
	qc::cu_key_sprint_name (cu_cl, G->TRUE_);
	// if (cu_keys > 1)
	if (cu_keys > 1.0f)
	{
		// sprint (cu_cl, "s left\n");
		qc::sprint (cu_cl, qstr::s_left_nl);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// sprint (cu_cl, " left\n");
	qc::sprint (cu_cl, qstr::left_nl);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_item_keys_runes.qc:168
float cu_key_take_golds (Ent cu_cl, float cu_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_take_golds);
	float cu_keys, t0;
	// float cu_keys = cu_key_count_gold(cu_cl);
	cu_keys = qc::cu_key_count_gold (cu_cl);
	// if (cu_keys < cu_num)
	if (cu_keys < cu_num)
	{
		// return cu_FALSE; // we're dry
		return 0.0f;
	}
	// if (cu_keys == cu_num)
	if (cu_keys == cu_num)
	{
		// cu_cl.worldtype -= 16 * (cu_num - 1);
		t0 = E (cu_cl)->worldtype - (16.0f * (cu_num - 1.0f));
		cu_cl.set (&qfields::worldtype, t0);
		// cu_cl.items = cu_not(cu_cl.items, cu_IT_KEY2);
		cu_cl.set (&qfields::items, qc::cu_not (E (cu_cl)->items, G->QVR_VRBITS0_MAINHAND_BUSY_));
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_cl.worldtype -= 16 * cu_num;
	t0 = E (cu_cl)->worldtype - (16.0f * cu_num);
	cu_cl.set (&qfields::worldtype, t0);
	// cu_keys = cu_key_count_gold(cu_cl);
	cu_keys = qc::cu_key_count_gold (cu_cl);
	// sprint (cu_cl, "You have ");
	qc::sprint (cu_cl, qstr::you_have);
	// sprint (cu_cl, ftos(cu_keys));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (cu_keys).bits ())));
	// cu_key_sprint_name(cu_cl, cu_TRUE);
	qc::cu_key_sprint_name (cu_cl, G->TRUE_);
	// if (cu_keys > 1)
	if (cu_keys > 1.0f)
	{
		// sprint (cu_cl, "s left\n");
		qc::sprint (cu_cl, qstr::s_left_nl);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// sprint (cu_cl, " left\n");
	qc::sprint (cu_cl, qstr::left_nl);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_item_keys_runes.qc:195
void cu_key_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_touch);
	const Ent self = game::self ();
	float cu_gave, t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// float cu_gave = cu_FALSE;
	cu_gave = 0.0f;
	// if (self.items == cu_IT_KEY1)
	if (self->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
	{
		// cu_gave = cu_key_give_silver(other);
		cu_gave = qc::cu_key_give_silver (G->other);
		// else if (self.items == cu_IT_KEY2)
	}
	else if (self->items == G->QVR_VRBITS0_MAINHAND_BUSY_)
	{
		// cu_gave = cu_key_give_gold(other);
		cu_gave = qc::cu_key_give_gold (G->other);
	}
	// if (!cu_gave) return;
	if (!QI (cu_gave))
	{
		return;
	}
	// sound (other, cu_CHAN_ITEM, self.noise, 1, cu_ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->noise, 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.model = cu_string_null;
	self.set (&qfields::model, G->cu_string_null);
	// cu_activator = other;
	G->cu_activator = G->other;
	// cu_SUB_UseTargets();    // fire all targets / killtargets
	qc::cu_SUB_UseTargets ();
	// }
}

// copper/cu_item_keys_runes.qc:227
game::Str cu_key_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_key_sound);
	// if (world.worldtype == 1)
	if (E (G->world)->worldtype == 1.0f)
	{
		// return "misc/runekey.wav";
		return qstr::misc_runekey_wav;
	}
	// if (world.worldtype == 2)
	if (E (G->world)->worldtype == 2.0f)
	{
		// return "misc/basekey.wav";
		return qstr::misc_basekey_wav;
	}
	// return "misc/medkey.wav";
	return qstr::misc_medkey_wav;
}

// copper/cu_item_keys_runes.qc:237
void cu_key_setsounds (Ent self)
{
	const FnFrame frame (fnum::cu_key_setsounds);
	int cu_key;
	// string cu_key = cu_key_sound();
	cu_key = qc::cu_key_sound ().id ();
	// cu_precache_sound_safe (cu_key);
	qc::cu_precache_sound_safe (game::Str (cu_key));
	// self.noise = cu_key;
	self.set (&qfields::noise, game::Str (cu_key));
	// }
}

/*cu:QUAKED item_key1 (0 .5 .5) (-16 -16 -24) (16 16 32) ? ? SUSPENDED
Silver key. Player can carry up to 15. In order for keys to work you MUST set your maps worldtype (see worldspawn).

Keys:
"target"		fired when picked up
*/
// copper/cu_item_keys_runes.qc:261
void cu_item_key1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_key1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (world.worldtype == 0)
	switch (qcpp_case (E (G->world)->worldtype))
	{
		case 0:
			// cu_precache_model_safe ("progs/m_key.mdl");
			qc::cu_precache_model_safe (self, qstr::progs_m_key_mdl);
			// setmodel (self, "progs/m_key.mdl");
			bi::setmodel (self, qstr::progs_m_key_mdl);
			// cu_keyType = "Key";
			G->cu_keyType = qstr::key;
			// self.skin = 0;
			self.set (&qfields::skin, 0.0f);
			// else if (world.worldtype == 1)
			break;
		case 1:
			// cu_precache_model_safe ("progs/r_key.mdl");
			qc::cu_precache_model_safe (self, qstr::progs_r_key_mdl);
			// setmodel (self, "progs/r_key.mdl");
			bi::setmodel (self, qstr::progs_r_key_mdl);
			// cu_keyType = "Runekey";
			G->cu_keyType = qstr::runekey;
			// self.skin = 0;
			self.set (&qfields::skin, 0.0f);
			// else if (world.worldtype == 2)
			break;
		case 2:
			// cu_precache_model2_safe ("progs/b_s_key.mdl");
			qc::cu_precache_model2_safe (self, qstr::progs_b_s_key_mdl);
			// setmodel (self, "progs/b_s_key.mdl");
			bi::setmodel (self, qstr::progs_b_s_key_mdl);
			// cu_keyType = "Keycard";
			G->cu_keyType = qstr::keycard;
			break;
	}
	// cu_key_setsounds();
	qc::cu_key_setsounds (self);
	// self.touch = cu_key_touch;
	self.set (&qfields::touch, G->cu_key_touch);
	// self.items = cu_IT_KEY1;
	self.set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// cu_StartItem ();
	qc::cu_StartItem (self);
	// }
}

/*cu:QUAKED item_key2 (.5 .5 0) (-16 -16 -24) (16 16 32) ? ? SUSPENDED
Gold key. Player can carry up to 15. In order for keys to work you MUST set your maps worldtype (see worldspawn).

Keys:
"target"		fired when picked up
*/
// copper/cu_item_keys_runes.qc:307
void cu_item_key2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_key2);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (world.worldtype == 0)
	switch (qcpp_case (E (G->world)->worldtype))
	{
		case 0:
			// cu_precache_model_safe ("progs/m_key.mdl");
			qc::cu_precache_model_safe (self, qstr::progs_m_key_mdl);
			// setmodel (self, "progs/m_key.mdl");
			bi::setmodel (self, qstr::progs_m_key_mdl);
			// cu_keyType = "Key";
			G->cu_keyType = qstr::key;
			// self.skin = 1;
			self.set (&qfields::skin, 1.0f);
			// else if (world.worldtype == 1)
			break;
		case 1:
			// cu_precache_model_safe ("progs/r_key.mdl");
			qc::cu_precache_model_safe (self, qstr::progs_r_key_mdl);
			// setmodel (self, "progs/r_key.mdl");
			bi::setmodel (self, qstr::progs_r_key_mdl);
			// cu_keyType = "Runekey";
			G->cu_keyType = qstr::runekey;
			// self.skin = 1;
			self.set (&qfields::skin, 1.0f);
			// else if (world.worldtype == 2)
			break;
		case 2:
			// cu_precache_model2_safe ("progs/b_g_key.mdl");
			qc::cu_precache_model2_safe (self, qstr::progs_b_g_key_mdl);
			// setmodel (self, "progs/b_g_key.mdl");
			bi::setmodel (self, qstr::progs_b_g_key_mdl);
			// cu_keyType = "Keycard";
			G->cu_keyType = qstr::keycard;
			break;
	}
	// cu_key_setsounds();
	qc::cu_key_setsounds (self);
	// self.touch = cu_key_touch;
	self.set (&qfields::touch, G->cu_key_touch);
	// self.items = cu_IT_KEY2;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// cu_StartItem ();
	qc::cu_StartItem (self);
	// }
}

// copper/cu_item_keys_runes.qc:346
void cu_sigil_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sigil_touch);
	const Ent self = game::self ();
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.model = cu_string_null;
	self.set (&qfields::model, G->cu_string_null);
	// serverflags |= self.cu_svflags;
	G->serverflags = (float)((int)G->serverflags | (int)self->cu_jump_flag);
	// self.classname = cu_string_null;  // so rune doors won't find it
	self.set (&qfields::classname, G->cu_string_null);
	// cu_activator = other;
	G->cu_activator = G->other;
	// cu_SUB_UseTargets();    // fire all targets / killtargets
	qc::cu_SUB_UseTargets ();
	// centerprint (other, self.message);
	qc::centerprint (G->other, self->message);
	// sound (other, cu_CHAN_ITEM, self.noise, 1, cu_ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->noise, 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// }
}

/*cu:QUAKED item_sigil (0 .5 .5) (-16 -16 -24) (16 16 32) E1 E2 E3 E4 SUSPENDED
End of episode rune. Can be customized through keyvalue manipulation to serve as any generic cross-map inventory item.

Flags:
"E1 -E4" sets episode
"SUSPENDED" do not drop to floor on spawn

Keys:
"noise" override pickup noise
"svflags" set a serverflag other than the episode 1-4 flags on pickup
"model" specify any model
"message" override pickup message
"target" entity to trigger when picked up
"targetname" entity name
*/
// copper/cu_item_keys_runes.qc:423
void cu_item_sigil (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_sigil);
	float t0;
	int cu_msg;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (!self.noise)
	if (QCPP_SNOT (self->noise))
	{
		// self.noise = "misc/runekey.wav";
		self.set (&qfields::noise, qstr::misc_runekey_wav);
	}
	// cu_precache_sound_safe (self.noise);
	qc::cu_precache_sound_safe (self->noise);
	// cu_msg = "You got the rune!";
	cu_msg = qstr::you_got_the_rune.id ();
	// if (self.spawnflags & 8)
	if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		// cu_precache_model2_safe ("progs/end4.mdl");
		qc::cu_precache_model2_safe (self, qstr::progs_end4_mdl);
		// setmodel (self, "progs/end4.mdl");
		bi::setmodel (self, qstr::progs_end4_mdl);
		// cu_msg = "You got the rune\n of Elder Magic!";
		cu_msg = qstr::you_got_the_rune_nl_of.id ();
		// self.cu_svflags = 8;
		QSETF (self, fld::cu_svflags, 791035, 8.0f);
		// else if (self.spawnflags & 4)
	}
	else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		// cu_precache_model2_safe ("progs/end3.mdl");
		qc::cu_precache_model2_safe (self, qstr::progs_end3_mdl);
		// setmodel (self, "progs/end3.mdl");
		bi::setmodel (self, qstr::progs_end3_mdl);
		// cu_msg = "You got the rune\n of Hell Magic!";
		cu_msg = qstr::you_got_the_rune_nl_of_2.id ();
		// self.cu_svflags = 4;
		QSETF (self, fld::cu_svflags, 791048, 4.0f);
		// else if (self.spawnflags & 2)
	}
	else if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_precache_model2_safe ("progs/end2.mdl");
		qc::cu_precache_model2_safe (self, qstr::progs_end2_mdl);
		// setmodel (self, "progs/end2.mdl");
		bi::setmodel (self, qstr::progs_end2_mdl);
		// cu_msg = "You got the rune\n of Black Magic!";
		cu_msg = qstr::you_got_the_rune_nl_of_3.id ();
		// self.cu_svflags = 2;
		QSETF (self, fld::cu_svflags, 791061, 2.0f);
		// else if (self.spawnflags & 1)
	}
	else if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_precache_model_safe ("progs/end1.mdl");
		qc::cu_precache_model_safe (self, qstr::progs_end1_mdl);
		// setmodel (self, "progs/end1.mdl");
		bi::setmodel (self, qstr::progs_end1_mdl);
		// cu_msg = "You got the rune\n of Earth Magic!";
		cu_msg = qstr::you_got_the_rune_nl_of_4.id ();
		// self.cu_svflags = 1;
		QSETF (self, fld::cu_svflags, 791074, 1.0f);
		// else
		// if (!self.model)
	}
	else
	{
		if (QCPP_SNOT (self->model))
		{
			// self.model = "progs/end1.mdl";
			self.set (&qfields::model, qstr::progs_end1_mdl);
		}
		// cu_precache_model2_safe(self.model);
		qc::cu_precache_model2_safe (self, self->model);
		// setmodel(self, self.model);
		bi::setmodel (self, self->model);
		// if (!self.cu_svflags)
		if (!QI (self->cu_jump_flag))
		{
			// dprint("\bwarning:\b no serverflag or episode set for item_sigil");
			bi::dprint (qstr::no_serverflag_or_episode_set_for);
			// self.cu_svflags = 16;
			QSETF (self, fld::cu_svflags, 791091, 16.0f);
		}
		// if (self.message == cu_string_null)
	}
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		// self.message = cu_msg;
		self.set (&qfields::message, game::Str (cu_msg));
	}
	// self.spawnflags = cu_not(self.spawnflags, cu_SVFL_ALLEPISODES);
	self.set (&qfields::spawnflags, qc::cu_not (self->spawnflags, G->VR_GRAB_AMMO_POUCH_));
	// if (self.spawnflags & 16)
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - 16 + cu_ITEM_SUSPENDED;
		self.set (&qfields::spawnflags, (self->spawnflags - 16.0f) + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// self.touch = cu_sigil_touch;
	self.set (&qfields::touch, G->cu_sigil_touch);
	// setsize (self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// cu_StartItem ();
	qc::cu_StartItem (self);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_key_count_silver ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_key_count_silver (Ent (I (OFS_PARM0)));
}
void cu_key_count_gold ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_key_count_gold (Ent (I (OFS_PARM0)));
}
void cu_key_sprint_name ()
{
	float* const qg = qcvm->globals;
	qc::cu_key_sprint_name (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_key_give_silver ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_key_give_silver (Ent (I (OFS_PARM0)));
}
void cu_key_take_silver ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_key_take_silver (Ent (I (OFS_PARM0)));
}
void cu_key_take_silvers ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_key_take_silvers (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void cu_key_give_gold ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_key_give_gold (Ent (I (OFS_PARM0)));
}
void cu_key_take_gold ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_key_take_gold (Ent (I (OFS_PARM0)));
}
void cu_key_take_golds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_key_take_golds (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void cu_key_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_key_touch ();
	QCPP_DONEG ();
}
void cu_key_sound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_key_sound ().id ();
}
void cu_key_setsounds ()
{
	float* const qg = qcvm->globals;
	qc::cu_key_setsounds (game::self ());
	QCPP_DONEG ();
}
void cu_item_key1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_key1 (game::self ());
	QCPP_DONEG ();
}
void cu_item_key2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_key2 (game::self ());
	QCPP_DONEG ();
}
void cu_sigil_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_sigil_touch ();
	QCPP_DONEG ();
}
void cu_item_sigil ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_sigil (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
