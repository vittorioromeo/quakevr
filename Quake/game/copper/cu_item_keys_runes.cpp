// cu_item_keys_runes.cpp -- the game code of QuakeC's copper/cu_item_keys_runes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int items = 58;
constexpr int worldtype = 458;
constexpr int solid = 9;
constexpr int model = 29;
constexpr int noise = 101;
constexpr int skin = 31;
constexpr int touch = 42;
constexpr int classname = 28;
constexpr int cu_svflags = 4308;
constexpr int message = 99;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int ftos = 23;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_item_keys_runes.qc:19
float cu_key_count_silver (int cu_cl)
{
	QCPP_ENTERF(22025, 3);
	// if (!(cu_cl.items & cu_IT_KEY1))
	if (!QI((float)((int)E(cu_cl)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_)))
	{
		// return 0;
		return QRET(0.0f);
	}
	// return (cu_cl.worldtype & 15) + 1;
	return QRET((float)((int)E(cu_cl)->worldtype & (int)15.0f) + 1.0f);
}

// copper/cu_item_keys_runes.qc:26
float cu_key_count_gold (int cu_cl)
{
	QCPP_ENTERF(22026, 3);
	// if (!(cu_cl.items & cu_IT_KEY2))
	if (!QI((float)((int)E(cu_cl)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_)))
	{
		// return 0;
		return QRET(0.0f);
	}
	// return (cu_cl.worldtype & 240)/16 + 1;
	return QRET(((float)((int)E(cu_cl)->worldtype & (int)240.0f) / 16.0f) + 1.0f);
}

// copper/cu_item_keys_runes.qc:33
void cu_key_sprint_name (int cu_cl, float cu_gold)
{
	QCPP_ENTERF(22027, 2);
	// if (cu_gold) sprint(cu_cl, " Gold ");
	if (cu_gold != 0.0f)
	{
		qc::sprint(cu_cl, QSTR(75750, " Gold "));
		// else sprint(cu_cl, " Silver ");
	}
	else
	{
		qc::sprint(cu_cl, QSTR(75751, " Silver "));
		// sprint(cu_cl, cu_keyType);
	}
	qc::sprint(cu_cl, G->cu_keyType);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_keys_runes.qc:40
float cu_key_give_silver (int cu_cl)
{
	QCPP_ENTERF(22028, 3);
	// if (!(cu_cl.items & cu_IT_KEY1))
	if (!QI((float)((int)E(cu_cl)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_)))
	{
		// sprint (cu_cl, "You got the");
		qc::sprint(cu_cl, QSTR(75752, "You got the"));
		// cu_key_sprint_name(cu_cl, cu_FALSE);
		qc::cu_key_sprint_name(cu_cl, G->cVR_OffHand);
		// sprint (cu_cl, "\n");
		qc::sprint(cu_cl, QSTR(53510, "\n"));
		// cu_cl.items |= cu_IT_KEY1;
		QSETF(cu_cl, fld::items, 790586, (float)((int)E(cu_cl)->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if ((cu_cl.worldtype & 15) == 15)
	if ((float)((int)E(cu_cl)->worldtype & (int)15.0f) == 15.0f)
	{
		// return cu_FALSE; // we're full
		return QRET(0.0f);
	}
	// cu_cl.worldtype += 1;
	QSETF(cu_cl, fld::worldtype, 790596, E(cu_cl)->worldtype + 1.0f);
	// sprint (cu_cl, "You have ");
	qc::sprint(cu_cl, QSTR(75753, "You have "));
	// sprint (cu_cl, ftos(cu_key_count_silver(cu_cl)));
	QBUILTIN(qb::ftos, qc::cu_key_count_silver(cu_cl));
	qc::sprint(cu_cl, QI(F(OFS_RETURN)));
	// cu_key_sprint_name(cu_cl, cu_FALSE);
	qc::cu_key_sprint_name(cu_cl, G->cVR_OffHand);
	// sprint (cu_cl, "s\n");
	qc::sprint(cu_cl, QSTR(75754, "s\n"));
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_item_keys_runes.qc:64
float cu_key_take_silver (int cu_cl)
{
	QCPP_ENTERF(22029, 3);
	float cu_keys;
	// if (!(cu_cl.items & cu_IT_KEY1))
	if (!QI((float)((int)E(cu_cl)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_)))
	{
		// return cu_FALSE; // we're dry
		return QRET(0.0f);
	}
	// if ((cu_cl.worldtype & 15) == 0)
	if ((float)((int)E(cu_cl)->worldtype & (int)15.0f) == 0.0f)
	{
		// cu_cl.items = cu_not(cu_cl.items, cu_IT_KEY1);
		F(OFS_RETURN) = qc::cu_not(E(cu_cl)->items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		QSETF(cu_cl, fld::items, 790626, F(OFS_RETURN));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_cl.worldtype -= 1;
	QSETF(cu_cl, fld::worldtype, 790631, E(cu_cl)->worldtype - 1.0f);
	// float cu_keys = cu_key_count_silver(cu_cl);
	cu_keys = qc::cu_key_count_silver(cu_cl);
	// sprint (cu_cl, "You have ");
	qc::sprint(cu_cl, QSTR(75753, "You have "));
	// sprint (cu_cl, ftos(cu_keys));
	QBUILTIN(qb::ftos, cu_keys);
	qc::sprint(cu_cl, QI(F(OFS_RETURN)));
	// cu_key_sprint_name(cu_cl, cu_FALSE);
	qc::cu_key_sprint_name(cu_cl, G->cVR_OffHand);
	// if (cu_keys > 1)
	if (cu_keys > 1.0f)
	{
		// sprint (cu_cl, "s left\n");
		qc::sprint(cu_cl, QSTR(75755, "s left\n"));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// sprint (cu_cl, " left\n");
	qc::sprint(cu_cl, QSTR(54325, " left\n"));
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_item_keys_runes.qc:91
float cu_key_take_silvers (int cu_cl, float cu_num)
{
	QCPP_ENTERF(22030, 2);
	float cu_keys, t0;
	// float cu_keys = cu_key_count_silver(cu_cl);
	cu_keys = qc::cu_key_count_silver(cu_cl);
	// if (cu_keys < cu_num)
	if (cu_keys < cu_num)
	{
		// return cu_FALSE; // we're dry
		return QRET(0.0f);
	}
	// if (cu_keys == cu_num)
	if (cu_keys == cu_num)
	{
		// cu_cl.worldtype -= cu_num - 1;
		t0 = E(cu_cl)->worldtype - (cu_num - 1.0f);
		QSETF(cu_cl, fld::worldtype, 790668, t0);
		// cu_cl.items = cu_not(cu_cl.items, cu_IT_KEY1);
		F(OFS_RETURN) = qc::cu_not(E(cu_cl)->items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		QSETF(cu_cl, fld::items, 790673, F(OFS_RETURN));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_cl.worldtype -= cu_num;
	QSETF(cu_cl, fld::worldtype, 790678, E(cu_cl)->worldtype - cu_num);
	// cu_keys = cu_key_count_silver(cu_cl);
	cu_keys = qc::cu_key_count_silver(cu_cl);
	// sprint (cu_cl, "You have ");
	qc::sprint(cu_cl, QSTR(75753, "You have "));
	// sprint (cu_cl, ftos(cu_keys));
	QBUILTIN(qb::ftos, cu_keys);
	qc::sprint(cu_cl, QI(F(OFS_RETURN)));
	// cu_key_sprint_name(cu_cl, cu_FALSE);
	qc::cu_key_sprint_name(cu_cl, G->cVR_OffHand);
	// if (cu_keys > 1)
	if (cu_keys > 1.0f)
	{
		// sprint (cu_cl, "s left\n");
		qc::sprint(cu_cl, QSTR(75755, "s left\n"));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// sprint (cu_cl, " left\n");
	qc::sprint(cu_cl, QSTR(54325, " left\n"));
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_item_keys_runes.qc:118
float cu_key_give_gold (int cu_cl)
{
	QCPP_ENTERF(22031, 3);
	// if (!(cu_cl.items & cu_IT_KEY2))
	if (!QI((float)((int)E(cu_cl)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_)))
	{
		// sprint (cu_cl, "You got the");
		qc::sprint(cu_cl, QSTR(75752, "You got the"));
		// cu_key_sprint_name(cu_cl, cu_TRUE);
		qc::cu_key_sprint_name(cu_cl, G->TRUE_);
		// sprint (cu_cl, "\n");
		qc::sprint(cu_cl, QSTR(53510, "\n"));
		// cu_cl.items |= cu_IT_KEY2;
		QSETF(cu_cl, fld::items, 790718, (float)((int)E(cu_cl)->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if ((cu_cl.worldtype & 240) == 240)
	if ((float)((int)E(cu_cl)->worldtype & (int)240.0f) == 240.0f)
	{
		// return cu_FALSE; // we're full
		return QRET(0.0f);
	}
	// cu_cl.worldtype += 16;
	QSETF(cu_cl, fld::worldtype, 790728, E(cu_cl)->worldtype + 16.0f);
	// sprint (cu_cl, "You have ");
	qc::sprint(cu_cl, QSTR(75753, "You have "));
	// sprint (cu_cl, ftos(cu_key_count_gold(cu_cl)));
	QBUILTIN(qb::ftos, qc::cu_key_count_gold(cu_cl));
	qc::sprint(cu_cl, QI(F(OFS_RETURN)));
	// cu_key_sprint_name(cu_cl, cu_TRUE);
	qc::cu_key_sprint_name(cu_cl, G->TRUE_);
	// sprint (cu_cl, "s\n");
	qc::sprint(cu_cl, QSTR(75754, "s\n"));
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_item_keys_runes.qc:142
float cu_key_take_gold (int cu_cl)
{
	QCPP_ENTERF(22032, 3);
	float cu_keys;
	// if (!(cu_cl.items & cu_IT_KEY2))
	if (!QI((float)((int)E(cu_cl)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_)))
	{
		// return cu_FALSE; // we're dry
		return QRET(0.0f);
	}
	// if ((cu_cl.worldtype & 240) == 0)
	if ((float)((int)E(cu_cl)->worldtype & (int)240.0f) == 0.0f)
	{
		// cu_cl.items = cu_not(cu_cl.items, cu_IT_KEY2);
		F(OFS_RETURN) = qc::cu_not(E(cu_cl)->items, G->QVR_VRBITS0_MAINHAND_BUSY_);
		QSETF(cu_cl, fld::items, 790758, F(OFS_RETURN));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_cl.worldtype -= 16;
	QSETF(cu_cl, fld::worldtype, 790763, E(cu_cl)->worldtype - 16.0f);
	// float cu_keys = cu_key_count_gold(cu_cl);
	cu_keys = qc::cu_key_count_gold(cu_cl);
	// sprint (cu_cl, "You have ");
	qc::sprint(cu_cl, QSTR(75753, "You have "));
	// sprint (cu_cl, ftos(cu_keys));
	QBUILTIN(qb::ftos, cu_keys);
	qc::sprint(cu_cl, QI(F(OFS_RETURN)));
	// cu_key_sprint_name(cu_cl, cu_TRUE);
	qc::cu_key_sprint_name(cu_cl, G->TRUE_);
	// if (cu_keys > 1)
	if (cu_keys > 1.0f)
	{
		// sprint (cu_cl, "s left\n");
		qc::sprint(cu_cl, QSTR(75755, "s left\n"));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// sprint (cu_cl, " left\n");
	qc::sprint(cu_cl, QSTR(54325, " left\n"));
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_item_keys_runes.qc:168
float cu_key_take_golds (int cu_cl, float cu_num)
{
	QCPP_ENTERF(22033, 2);
	float cu_keys, t0;
	// float cu_keys = cu_key_count_gold(cu_cl);
	cu_keys = qc::cu_key_count_gold(cu_cl);
	// if (cu_keys < cu_num)
	if (cu_keys < cu_num)
	{
		// return cu_FALSE; // we're dry
		return QRET(0.0f);
	}
	// if (cu_keys == cu_num)
	if (cu_keys == cu_num)
	{
		// cu_cl.worldtype -= 16 * (cu_num - 1);
		t0 = E(cu_cl)->worldtype - (16.0f * (cu_num - 1.0f));
		QSETF(cu_cl, fld::worldtype, 790801, t0);
		// cu_cl.items = cu_not(cu_cl.items, cu_IT_KEY2);
		F(OFS_RETURN) = qc::cu_not(E(cu_cl)->items, G->QVR_VRBITS0_MAINHAND_BUSY_);
		QSETF(cu_cl, fld::items, 790806, F(OFS_RETURN));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_cl.worldtype -= 16 * cu_num;
	t0 = E(cu_cl)->worldtype - (16.0f * cu_num);
	QSETF(cu_cl, fld::worldtype, 790812, t0);
	// cu_keys = cu_key_count_gold(cu_cl);
	cu_keys = qc::cu_key_count_gold(cu_cl);
	// sprint (cu_cl, "You have ");
	qc::sprint(cu_cl, QSTR(75753, "You have "));
	// sprint (cu_cl, ftos(cu_keys));
	QBUILTIN(qb::ftos, cu_keys);
	qc::sprint(cu_cl, QI(F(OFS_RETURN)));
	// cu_key_sprint_name(cu_cl, cu_TRUE);
	qc::cu_key_sprint_name(cu_cl, G->TRUE_);
	// if (cu_keys > 1)
	if (cu_keys > 1.0f)
	{
		// sprint (cu_cl, "s left\n");
		qc::sprint(cu_cl, QSTR(75755, "s left\n"));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// sprint (cu_cl, " left\n");
	qc::sprint(cu_cl, QSTR(54325, " left\n"));
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_item_keys_runes.qc:195
void cu_key_touch ()
{
	QCPP_ENTERF(22034, 1);
	float cu_gave, t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// float cu_gave = cu_FALSE;
	cu_gave = 0.0f;
	// if (self.items == cu_IT_KEY1)
	if (E(G->self)->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
	{
		// cu_gave = cu_key_give_silver(other);
		cu_gave = qc::cu_key_give_silver(G->other);
		// else if (self.items == cu_IT_KEY2)
	}
	else if (E(G->self)->items == G->QVR_VRBITS0_MAINHAND_BUSY_)
	{
		// cu_gave = cu_key_give_gold(other);
		cu_gave = qc::cu_key_give_gold(G->other);
	}
	// if (!cu_gave) return;
	if (!QI(cu_gave))
	{
		QCPP_LEAVE(); return;
	}
	// sound (other, cu_CHAN_ITEM, self.noise, 1, cu_ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 790867, 0.0f);
	// self.model = cu_string_null;
	QSETI(G->self, fld::model, 790869, G->cu_string_null);
	// cu_activator = other;
	G->cu_activator = G->other;
	// cu_SUB_UseTargets();    // fire all targets / killtargets
	qc::cu_SUB_UseTargets();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_keys_runes.qc:227
int cu_key_sound ()
{
	QCPP_ENTERF(22035, 3);
	// if (world.worldtype == 1)
	if (E(G->world)->worldtype == 1.0f)
	{
		// return "misc/runekey.wav";
		return QRET(QSTR(53968, "misc/runekey.wav"));
	}
	// if (world.worldtype == 2)
	if (E(G->world)->worldtype == 2.0f)
	{
		// return "misc/basekey.wav";
		return QRET(QSTR(53969, "misc/basekey.wav"));
	}
	// return "misc/medkey.wav";
	return QRET(QSTR(53967, "misc/medkey.wav"));
}

// copper/cu_item_keys_runes.qc:237
void cu_key_setsounds ()
{
	QCPP_ENTERF(22036, 1);
	int cu_key;
	// string cu_key = cu_key_sound();
	cu_key = qc::cu_key_sound();
	// cu_precache_sound_safe (cu_key);
	qc::cu_precache_sound_safe(cu_key);
	// self.noise = cu_key;
	QSETI(G->self, fld::noise, 790887, cu_key);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED item_key1 (0 .5 .5) (-16 -16 -24) (16 16 32) ? ? SUSPENDED
Silver key. Player can carry up to 15. In order for keys to work you MUST set your maps worldtype (see worldspawn).

Keys:
"target"		fired when picked up
*/
// copper/cu_item_keys_runes.qc:261
void cu_item_key1 ()
{
	QCPP_ENTERF(22037, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (world.worldtype == 0)
	switch (qcpp_case(E(G->world)->worldtype))
	{
	case 0:
		// cu_precache_model_safe ("progs/m_key.mdl");
		qc::cu_precache_model_safe(QSTR(75756, "progs/m_key.mdl"));
		// setmodel (self, "progs/m_key.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75756, "progs/m_key.mdl"));
		// cu_keyType = "Key";
		G->cu_keyType = QSTR(75757, "Key");
		// self.skin = 0;
		QSETF(G->self, fld::skin, 790903, 0.0f);
		// else if (world.worldtype == 1)
		break;
	case 1:
		// cu_precache_model_safe ("progs/r_key.mdl");
		qc::cu_precache_model_safe(QSTR(75758, "progs/r_key.mdl"));
		// setmodel (self, "progs/r_key.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75758, "progs/r_key.mdl"));
		// cu_keyType = "Runekey";
		G->cu_keyType = QSTR(75759, "Runekey");
		// self.skin = 0;
		QSETF(G->self, fld::skin, 790915, 0.0f);
		// else if (world.worldtype == 2)
		break;
	case 2:
		// cu_precache_model2_safe ("progs/b_s_key.mdl");
		qc::cu_precache_model2_safe(QSTR(53974, "progs/b_s_key.mdl"));
		// setmodel (self, "progs/b_s_key.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53974, "progs/b_s_key.mdl"));
		// cu_keyType = "Keycard";
		G->cu_keyType = QSTR(75760, "Keycard");
		break;
	}
	// cu_key_setsounds();
	qc::cu_key_setsounds();
	// self.touch = cu_key_touch;
	QSETI(G->self, fld::touch, 790928, G->cu_key_touch);
	// self.items = cu_IT_KEY1;
	QSETF(G->self, fld::items, 790930, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED item_key2 (.5 .5 0) (-16 -16 -24) (16 16 32) ? ? SUSPENDED
Gold key. Player can carry up to 15. In order for keys to work you MUST set your maps worldtype (see worldspawn).

Keys:
"target"		fired when picked up
*/
// copper/cu_item_keys_runes.qc:307
void cu_item_key2 ()
{
	QCPP_ENTERF(22038, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (world.worldtype == 0)
	switch (qcpp_case(E(G->world)->worldtype))
	{
	case 0:
		// cu_precache_model_safe ("progs/m_key.mdl");
		qc::cu_precache_model_safe(QSTR(75756, "progs/m_key.mdl"));
		// setmodel (self, "progs/m_key.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75756, "progs/m_key.mdl"));
		// cu_keyType = "Key";
		G->cu_keyType = QSTR(75757, "Key");
		// self.skin = 1;
		QSETF(G->self, fld::skin, 790951, 1.0f);
		// else if (world.worldtype == 1)
		break;
	case 1:
		// cu_precache_model_safe ("progs/r_key.mdl");
		qc::cu_precache_model_safe(QSTR(75758, "progs/r_key.mdl"));
		// setmodel (self, "progs/r_key.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75758, "progs/r_key.mdl"));
		// cu_keyType = "Runekey";
		G->cu_keyType = QSTR(75759, "Runekey");
		// self.skin = 1;
		QSETF(G->self, fld::skin, 790963, 1.0f);
		// else if (world.worldtype == 2)
		break;
	case 2:
		// cu_precache_model2_safe ("progs/b_g_key.mdl");
		qc::cu_precache_model2_safe(QSTR(53986, "progs/b_g_key.mdl"));
		// setmodel (self, "progs/b_g_key.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53986, "progs/b_g_key.mdl"));
		// cu_keyType = "Keycard";
		G->cu_keyType = QSTR(75760, "Keycard");
		break;
	}
	// cu_key_setsounds();
	qc::cu_key_setsounds();
	// self.touch = cu_key_touch;
	QSETI(G->self, fld::touch, 790976, G->cu_key_touch);
	// self.items = cu_IT_KEY2;
	QSETF(G->self, fld::items, 790978, G->QVR_VRBITS0_MAINHAND_BUSY_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_keys_runes.qc:346
void cu_sigil_touch ()
{
	QCPP_ENTERF(22039, 1);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 790990, 0.0f);
	// self.model = cu_string_null;
	QSETI(G->self, fld::model, 790992, G->cu_string_null);
	// serverflags |= self.cu_svflags;
	G->serverflags = (float)((int)G->serverflags | (int)E(G->self)->cu_jump_flag);
	// self.classname = cu_string_null;  // so rune doors won't find it
	QSETI(G->self, fld::classname, 790996, G->cu_string_null);
	// cu_activator = other;
	G->cu_activator = G->other;
	// cu_SUB_UseTargets();    // fire all targets / killtargets
	qc::cu_SUB_UseTargets();
	// centerprint (other, self.message);
	qc::centerprint(G->other, QI(QF(E(G->self)->message)));
	// sound (other, cu_CHAN_ITEM, self.noise, 1, cu_ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// }
	QCPP_LEAVE(); return;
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
void cu_item_sigil ()
{
	QCPP_ENTERF(22040, 1);
	float t0;
	int cu_msg;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.noise)
	if (QCPP_SNOT(E(G->self)->noise))
	{
		// self.noise = "misc/runekey.wav";
		QSETI(G->self, fld::noise, 791020, QSTR(53968, "misc/runekey.wav"));
	}
	// cu_precache_sound_safe (self.noise);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise)));
	// cu_msg = "You got the rune!";
	cu_msg = QSTR(53988, "You got the rune!");
	// if (self.spawnflags & 8)
	if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
	{
		// cu_precache_model2_safe ("progs/end4.mdl");
		qc::cu_precache_model2_safe(QSTR(53993, "progs/end4.mdl"));
		// setmodel (self, "progs/end4.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53993, "progs/end4.mdl"));
		// cu_msg = "You got the rune\n of Elder Magic!";
		cu_msg = QSTR(75761, "You got the rune\n of Elder Magic!");
		// self.cu_svflags = 8;
		QSETF(G->self, fld::cu_svflags, 791035, 8.0f);
		// else if (self.spawnflags & 4)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
	{
		// cu_precache_model2_safe ("progs/end3.mdl");
		qc::cu_precache_model2_safe(QSTR(53992, "progs/end3.mdl"));
		// setmodel (self, "progs/end3.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53992, "progs/end3.mdl"));
		// cu_msg = "You got the rune\n of Hell Magic!";
		cu_msg = QSTR(75762, "You got the rune\n of Hell Magic!");
		// self.cu_svflags = 4;
		QSETF(G->self, fld::cu_svflags, 791048, 4.0f);
		// else if (self.spawnflags & 2)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_precache_model2_safe ("progs/end2.mdl");
		qc::cu_precache_model2_safe(QSTR(53991, "progs/end2.mdl"));
		// setmodel (self, "progs/end2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53991, "progs/end2.mdl"));
		// cu_msg = "You got the rune\n of Black Magic!";
		cu_msg = QSTR(75763, "You got the rune\n of Black Magic!");
		// self.cu_svflags = 2;
		QSETF(G->self, fld::cu_svflags, 791061, 2.0f);
		// else if (self.spawnflags & 1)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_precache_model_safe ("progs/end1.mdl");
		qc::cu_precache_model_safe(QSTR(53990, "progs/end1.mdl"));
		// setmodel (self, "progs/end1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53990, "progs/end1.mdl"));
		// cu_msg = "You got the rune\n of Earth Magic!";
		cu_msg = QSTR(75764, "You got the rune\n of Earth Magic!");
		// self.cu_svflags = 1;
		QSETF(G->self, fld::cu_svflags, 791074, 1.0f);
		// else
		// if (!self.model)
	}
	else
	{
		if (QCPP_SNOT(E(G->self)->model))
		{
			// self.model = "progs/end1.mdl";
			QSETI(G->self, fld::model, 791080, QSTR(53990, "progs/end1.mdl"));
		}
		// cu_precache_model2_safe(self.model);
		qc::cu_precache_model2_safe(QI(QF(E(G->self)->model)));
		// setmodel(self, self.model);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
		// if (!self.cu_svflags)
		if (!QI(E(G->self)->cu_jump_flag))
		{
			// dprint("\bwarning:\b no serverflag or episode set for item_sigil");
			QBUILTIN(qb::dprint, QSTR(75765, "........ no serverflag or episode set for item_sigil"));
			// self.cu_svflags = 16;
			QSETF(G->self, fld::cu_svflags, 791091, 16.0f);
		}
		// if (self.message == cu_string_null)
	}
	if (QCPP_SEQ(E(G->self)->message, G->cu_string_null))
	{
		// self.message = cu_msg;
		QSETI(G->self, fld::message, 791096, cu_msg);
	}
	// self.spawnflags = cu_not(self.spawnflags, cu_SVFL_ALLEPISODES);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->spawnflags, G->VR_GRAB_AMMO_POUCH_);
	QSETF(G->self, fld::spawnflags, 791101, F(OFS_RETURN));
	// if (self.spawnflags & 16)
	if ((float)((int)E(G->self)->spawnflags & (int)16.0f) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - 16 + cu_ITEM_SUSPENDED;
		QSETF(G->self, fld::spawnflags, 791110, (E(G->self)->spawnflags - 16.0f) + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// self.touch = cu_sigil_touch;
	QSETI(G->self, fld::touch, 791112, G->cu_sigil_touch);
	// setsize (self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_key_count_silver ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_key_count_silver (I(OFS_PARM0));
}
void cu_key_count_gold ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_key_count_gold (I(OFS_PARM0));
}
void cu_key_sprint_name ()
{
	float *const qg = qcvm->globals;
	qc::cu_key_sprint_name (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_key_give_silver ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_key_give_silver (I(OFS_PARM0));
}
void cu_key_take_silver ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_key_take_silver (I(OFS_PARM0));
}
void cu_key_take_silvers ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_key_take_silvers (I(OFS_PARM0), F(OFS_PARM1));
}
void cu_key_give_gold ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_key_give_gold (I(OFS_PARM0));
}
void cu_key_take_gold ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_key_take_gold (I(OFS_PARM0));
}
void cu_key_take_golds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_key_take_golds (I(OFS_PARM0), F(OFS_PARM1));
}
void cu_key_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_key_touch ();
	QCPP_DONEG();
}
void cu_key_sound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_key_sound ();
}
void cu_key_setsounds ()
{
	float *const qg = qcvm->globals;
	qc::cu_key_setsounds ();
	QCPP_DONEG();
}
void cu_item_key1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_key1 ();
	QCPP_DONEG();
}
void cu_item_key2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_key2 ();
	QCPP_DONEG();
}
void cu_sigil_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_sigil_touch ();
	QCPP_DONEG();
}
void cu_item_sigil ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_sigil ();
	QCPP_DONEG();
}
} // namespace qct
