// cu_item_keys_runes.cpp -- the game code of QuakeC's copper/cu_item_keys_runes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_item_keys_runes.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int cu_svflags = 4308;
} // namespace fld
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
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_item_keys_runes.qc:19
float cu_key_count_silver (Ent cu_cl)
{
	QCPP_FN (cu_key_count_silver);
	if (!QI ((float)((int)E (cu_cl)->items & (int)qk::IT_KEY1)))
	{
		return 0.0f;
	}
	return (float)((int)E (cu_cl)->worldtype & (int)15.0f) + 1.0f;
}

// copper/cu_item_keys_runes.qc:26
float cu_key_count_gold (Ent cu_cl)
{
	QCPP_FN (cu_key_count_gold);
	if (!QI ((float)((int)E (cu_cl)->items & (int)qk::IT_KEY2)))
	{
		return 0.0f;
	}
	return ((float)((int)E (cu_cl)->worldtype & (int)240.0f) / 16.0f) + 1.0f;
}

// copper/cu_item_keys_runes.qc:33
void cu_key_sprint_name (Ent cu_cl, float cu_gold)
{
	QCPP_FN (cu_key_sprint_name);
	if (cu_gold != 0.0f)
	{
		qc::sprint (cu_cl, QS (" Gold "));
	}
	else
	{
		qc::sprint (cu_cl, QS (" Silver "));
	}
	qc::sprint (cu_cl, G->cu_keyType);
}

// copper/cu_item_keys_runes.qc:40
float cu_key_give_silver (Ent cu_cl)
{
	QCPP_FN (cu_key_give_silver);
	if (!QI ((float)((int)E (cu_cl)->items & (int)qk::IT_KEY1)))
	{
		qc::sprint (cu_cl, QS ("You got the"));
		qc::cu_key_sprint_name (cu_cl, 0.0f);
		qc::sprint (cu_cl, QS ("\n"));
		cu_cl.set (&qfields::items, (float)((int)E (cu_cl)->items | (int)qk::IT_KEY1));
		return 1.0f;
	}
	if ((float)((int)E (cu_cl)->worldtype & (int)15.0f) == 15.0f)
	{
		// we're full
		return 0.0f;
	}
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype + 1.0f);
	qc::sprint (cu_cl, QS ("You have "));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (qc::cu_key_count_silver (cu_cl)).bits ())));
	qc::cu_key_sprint_name (cu_cl, 0.0f);
	qc::sprint (cu_cl, QS ("s\n"));
	return 1.0f;
}

// copper/cu_item_keys_runes.qc:64
float cu_key_take_silver (Ent cu_cl)
{
	QCPP_FN (cu_key_take_silver);
	if (!QI ((float)((int)E (cu_cl)->items & (int)qk::IT_KEY1)))
	{
		// we're dry
		return 0.0f;
	}
	if ((float)((int)E (cu_cl)->worldtype & (int)15.0f) == 0.0f)
	{
		cu_cl.set (&qfields::items, qc::cu_not (E (cu_cl)->items, qk::IT_KEY1));
		return 1.0f;
	}
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype - 1.0f);
	float cu_keys = qc::cu_key_count_silver (cu_cl);
	qc::sprint (cu_cl, QS ("You have "));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (cu_keys).bits ())));
	qc::cu_key_sprint_name (cu_cl, 0.0f);
	if (cu_keys > 1.0f)
	{
		qc::sprint (cu_cl, QS ("s left\n"));
		return 1.0f;
	}
	qc::sprint (cu_cl, QS (" left\n"));
	return 1.0f;
}

// copper/cu_item_keys_runes.qc:91
float cu_key_take_silvers (Ent cu_cl, float cu_num)
{
	QCPP_FN (cu_key_take_silvers);
	float cu_keys = qc::cu_key_count_silver (cu_cl);
	if (cu_keys < cu_num)
	{
		// we're dry
		return 0.0f;
	}
	if (cu_keys == cu_num)
	{
		cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype - (cu_num - 1.0f));
		cu_cl.set (&qfields::items, qc::cu_not (E (cu_cl)->items, qk::IT_KEY1));
		return 1.0f;
	}
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype - cu_num);
	cu_keys = qc::cu_key_count_silver (cu_cl);
	qc::sprint (cu_cl, QS ("You have "));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (cu_keys).bits ())));
	qc::cu_key_sprint_name (cu_cl, 0.0f);
	if (cu_keys > 1.0f)
	{
		qc::sprint (cu_cl, QS ("s left\n"));
		return 1.0f;
	}
	qc::sprint (cu_cl, QS (" left\n"));
	return 1.0f;
}

// copper/cu_item_keys_runes.qc:118
float cu_key_give_gold (Ent cu_cl)
{
	QCPP_FN (cu_key_give_gold);
	if (!QI ((float)((int)E (cu_cl)->items & (int)qk::IT_KEY2)))
	{
		qc::sprint (cu_cl, QS ("You got the"));
		qc::cu_key_sprint_name (cu_cl, 1.0f);
		qc::sprint (cu_cl, QS ("\n"));
		cu_cl.set (&qfields::items, (float)((int)E (cu_cl)->items | (int)qk::IT_KEY2));
		return 1.0f;
	}
	if ((float)((int)E (cu_cl)->worldtype & (int)240.0f) == 240.0f)
	{
		// we're full
		return 0.0f;
	}
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype + 16.0f);
	qc::sprint (cu_cl, QS ("You have "));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (qc::cu_key_count_gold (cu_cl)).bits ())));
	qc::cu_key_sprint_name (cu_cl, 1.0f);
	qc::sprint (cu_cl, QS ("s\n"));
	return 1.0f;
}

// copper/cu_item_keys_runes.qc:142
float cu_key_take_gold (Ent cu_cl)
{
	QCPP_FN (cu_key_take_gold);
	if (!QI ((float)((int)E (cu_cl)->items & (int)qk::IT_KEY2)))
	{
		// we're dry
		return 0.0f;
	}
	if ((float)((int)E (cu_cl)->worldtype & (int)240.0f) == 0.0f)
	{
		cu_cl.set (&qfields::items, qc::cu_not (E (cu_cl)->items, qk::IT_KEY2));
		return 1.0f;
	}
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype - 16.0f);
	float cu_keys = qc::cu_key_count_gold (cu_cl);
	qc::sprint (cu_cl, QS ("You have "));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (cu_keys).bits ())));
	qc::cu_key_sprint_name (cu_cl, 1.0f);
	if (cu_keys > 1.0f)
	{
		qc::sprint (cu_cl, QS ("s left\n"));
		return 1.0f;
	}
	qc::sprint (cu_cl, QS (" left\n"));
	return 1.0f;
}

// copper/cu_item_keys_runes.qc:168
float cu_key_take_golds (Ent cu_cl, float cu_num)
{
	QCPP_FN (cu_key_take_golds);
	float cu_keys = qc::cu_key_count_gold (cu_cl);
	if (cu_keys < cu_num)
	{
		// we're dry
		return 0.0f;
	}
	if (cu_keys == cu_num)
	{
		cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype - (16.0f * (cu_num - 1.0f)));
		cu_cl.set (&qfields::items, qc::cu_not (E (cu_cl)->items, qk::IT_KEY2));
		return 1.0f;
	}
	cu_cl.set (&qfields::worldtype, E (cu_cl)->worldtype - (16.0f * cu_num));
	cu_keys = qc::cu_key_count_gold (cu_cl);
	qc::sprint (cu_cl, QS ("You have "));
	qc::sprint (cu_cl, game::Str (QI (bi::ftos (cu_keys).bits ())));
	qc::cu_key_sprint_name (cu_cl, 1.0f);
	if (cu_keys > 1.0f)
	{
		qc::sprint (cu_cl, QS ("s left\n"));
		return 1.0f;
	}
	qc::sprint (cu_cl, QS (" left\n"));
	return 1.0f;
}

// copper/cu_item_keys_runes.qc:195
void cu_key_touch ()
{
	QCPP_FN (cu_key_touch);
	const Ent self = game::self ();
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	float cu_gave = 0.0f;
	if (self->items == qk::IT_KEY1)
	{
		cu_gave = qc::cu_key_give_silver (G->other);
	}
	else if (self->items == qk::IT_KEY2)
	{
		cu_gave = qc::cu_key_give_gold (G->other);
	}
	if (!QI (cu_gave))
	{
		return;
	}
	qc::sound (G->other, qk::CHAN_ITEM, self->noise, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::model, G->cu_string_null);
	G->cu_activator = G->other;
	// fire all targets / killtargets
	qc::cu_SUB_UseTargets ();
}

// copper/cu_item_keys_runes.qc:227
game::Str cu_key_sound ()
{
	QCPP_FN (cu_key_sound);
	if (E (G->world)->worldtype == 1.0f)
	{
		return QS ("misc/runekey.wav");
	}
	if (E (G->world)->worldtype == 2.0f)
	{
		return QS ("misc/basekey.wav");
	}
	return QS ("misc/medkey.wav");
}

// copper/cu_item_keys_runes.qc:237
void cu_key_setsounds (Ent self)
{
	const FnFrame frame (fnum::cu_key_setsounds);
	int cu_key = qc::cu_key_sound ().id ();
	qc::cu_precache_sound_safe (game::Str (cu_key));
	self.set (&qfields::noise, game::Str (cu_key));
}

/*cu:QUAKED item_key1 (0 .5 .5) (-16 -16 -24) (16 16 32) ? ? SUSPENDED
Silver key. Player can carry up to 15. In order for keys to work you MUST set your maps worldtype (see worldspawn).

Keys:
"target"		fired when picked up
*/
// copper/cu_item_keys_runes.qc:261
void cu_item_key1 (Ent self)
{
	QCPP_FN (cu_item_key1);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	switch (qcpp_case (E (G->world)->worldtype))
	{
		case 0:
			qc::cu_precache_model_safe (self, QS ("progs/m_key.mdl"));
			bi::setmodel (self, QS ("progs/m_key.mdl"));
			G->cu_keyType = QS ("Key");
			self.set (&qfields::skin, 0.0f);
			break;
		case 1:
			qc::cu_precache_model_safe (self, QS ("progs/r_key.mdl"));
			bi::setmodel (self, QS ("progs/r_key.mdl"));
			G->cu_keyType = QS ("Runekey");
			self.set (&qfields::skin, 0.0f);
			break;
		case 2:
			qc::cu_precache_model2_safe (self, QS ("progs/b_s_key.mdl"));
			bi::setmodel (self, QS ("progs/b_s_key.mdl"));
			G->cu_keyType = QS ("Keycard");
			break;
	}
	qc::cu_key_setsounds (self);
	self.set (&qfields::touch, game::Fn (fnum::cu_key_touch));
	self.set (&qfields::items, qk::IT_KEY1);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::cu_StartItem (self);
}

/*cu:QUAKED item_key2 (.5 .5 0) (-16 -16 -24) (16 16 32) ? ? SUSPENDED
Gold key. Player can carry up to 15. In order for keys to work you MUST set your maps worldtype (see worldspawn).

Keys:
"target"		fired when picked up
*/
// copper/cu_item_keys_runes.qc:307
void cu_item_key2 (Ent self)
{
	QCPP_FN (cu_item_key2);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	switch (qcpp_case (E (G->world)->worldtype))
	{
		case 0:
			qc::cu_precache_model_safe (self, QS ("progs/m_key.mdl"));
			bi::setmodel (self, QS ("progs/m_key.mdl"));
			G->cu_keyType = QS ("Key");
			self.set (&qfields::skin, 1.0f);
			break;
		case 1:
			qc::cu_precache_model_safe (self, QS ("progs/r_key.mdl"));
			bi::setmodel (self, QS ("progs/r_key.mdl"));
			G->cu_keyType = QS ("Runekey");
			self.set (&qfields::skin, 1.0f);
			break;
		case 2:
			qc::cu_precache_model2_safe (self, QS ("progs/b_g_key.mdl"));
			bi::setmodel (self, QS ("progs/b_g_key.mdl"));
			G->cu_keyType = QS ("Keycard");
			break;
	}
	qc::cu_key_setsounds (self);
	self.set (&qfields::touch, game::Fn (fnum::cu_key_touch));
	self.set (&qfields::items, qk::IT_KEY2);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::cu_StartItem (self);
}

// copper/cu_item_keys_runes.qc:346
void cu_sigil_touch ()
{
	QCPP_FN (cu_sigil_touch);
	const Ent self = game::self ();
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::model, G->cu_string_null);
	G->serverflags = (float)((int)G->serverflags | (int)self->cu_jump_flag);
	// so rune doors won't find it
	self.set (&qfields::classname, G->cu_string_null);
	G->cu_activator = G->other;
	// fire all targets / killtargets
	qc::cu_SUB_UseTargets ();
	qc::centerprint (G->other, self->message);
	qc::sound (G->other, qk::CHAN_ITEM, self->noise, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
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
	QCPP_FN (cu_item_sigil);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SNOT (self->noise))
	{
		self.set (&qfields::noise, QS ("misc/runekey.wav"));
	}
	qc::cu_precache_sound_safe (self->noise);
	int cu_msg = QS ("You got the rune!").id ();
	if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		qc::cu_precache_model2_safe (self, QS ("progs/end4.mdl"));
		bi::setmodel (self, QS ("progs/end4.mdl"));
		cu_msg = QS ("You got the rune\n of Elder Magic!").id ();
		QSETF (self, fld::cu_svflags, 791035, 8.0f);
	}
	else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		qc::cu_precache_model2_safe (self, QS ("progs/end3.mdl"));
		bi::setmodel (self, QS ("progs/end3.mdl"));
		cu_msg = QS ("You got the rune\n of Hell Magic!").id ();
		QSETF (self, fld::cu_svflags, 791048, 4.0f);
	}
	else if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		qc::cu_precache_model2_safe (self, QS ("progs/end2.mdl"));
		bi::setmodel (self, QS ("progs/end2.mdl"));
		cu_msg = QS ("You got the rune\n of Black Magic!").id ();
		QSETF (self, fld::cu_svflags, 791061, 2.0f);
	}
	else if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		qc::cu_precache_model_safe (self, QS ("progs/end1.mdl"));
		bi::setmodel (self, QS ("progs/end1.mdl"));
		cu_msg = QS ("You got the rune\n of Earth Magic!").id ();
		QSETF (self, fld::cu_svflags, 791074, 1.0f);
	}
	else
	{
		if (QCPP_SNOT (self->model))
		{
			self.set (&qfields::model, QS ("progs/end1.mdl"));
		}
		qc::cu_precache_model2_safe (self, self->model);
		bi::setmodel (self, self->model);
		if (!QI (self->cu_jump_flag))
		{
			bi::dprint (QS ("\367\341\362\356\351\356\347\272 no serverflag or episode set for item_sigil"));
			QSETF (self, fld::cu_svflags, 791091, 16.0f);
		}
	}
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		self.set (&qfields::message, game::Str (cu_msg));
	}
	self.set (&qfields::spawnflags, qc::cu_not (self->spawnflags, qk::cu_SVFL_ALLEPISODES));
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		self.set (&qfields::spawnflags, (self->spawnflags - 16.0f) + qk::cu_ITEM_SUSPENDED);
	}
	self.set (&qfields::touch, game::Fn (fnum::cu_sigil_touch));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::cu_StartItem (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
