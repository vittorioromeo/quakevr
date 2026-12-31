// ad_client.cpp -- the game code of QuakeC's ad/ad_client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "game_texts.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client.qc:520
void ad_GotoNextMap ()
{
	QCPP_FN (ad_GotoNextMap);
	if (bi::cvar (QS ("samelevel")) != 0.0f)
	{
		bi::changelevel (G->mapname);
		return;
	}
	bi::changelevel (G->ad_nextmap);
}

// ad/ad_client.qc:645
Ent ad_SelectSpawnPoint ()
{
	QCPP_FN (ad_SelectSpawnPoint);
	float ad_pcount, ad_start2, ad_runeactive, t0, t1;
	int ad_spot, ad_thing;
	if (!G->ad_lastspawn)
	{
		G->ad_lastspawn = Ent (bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ());
	}
	t0 = (G->ad_developer > 0.0f) && (G->coop == 0.0f);
	if (t0 && (G->deathmatch == 0.0f))
	{
		ad_spot = bi::find (G->world, fld::classname, QS ("info_player_startdev")).ofs ();
		if (ad_spot)
		{
			bi::dprint (QS ("\333\303\314\311\305\316\324\337\323\320\301\327\316\335 Developer only start!\n"));
			return Ent (ad_spot);
		}
	}
	if (G->coop > 0.0f)
	{
		if (!G->ad_coop_ent)
		{
			return G->ad_lastspawn;
		}
		if (E (G->ad_coop_ent)->ad_classtype == qk::ad_CT_SPAWNSP)
		{
			return G->ad_lastspawn;
		}
		if (E (G->ad_lastspawn)->ad_classtype == qk::ad_CT_SPAWNSP)
		{
			G->ad_lastspawn = G->ad_coop_ent;
		}
		G->ad_lastspawn = E (G->ad_lastspawn)->owner;
		if ((float)((int)E (G->ad_lastspawn)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
		{
			ad_pcount = E (G->ad_coop_ent)->count;
			for (;;)
			{
				frame.loop ();
				if (!(ad_pcount > 0.0f))
					break;
				G->ad_lastspawn = E (G->ad_lastspawn)->owner;
				if (E (G->ad_lastspawn)->ad_estate == qk::ad_ESTATE_ON)
				{
					ad_pcount = -1.0f;
					continue;
				}
				ad_pcount = ad_pcount - 1.0f;
			}
		}
		if ((float)((int)E (G->ad_lastspawn)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
		{
			G->ad_lastspawn = Ent (bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ());
		}
		return G->ad_lastspawn;
	}
	if (G->deathmatch > 0.0f)
	{
		ad_spot = G->ad_lastspawn.ofs ();
	s489470:
		frame.loop ();
		ad_spot = bi::find (Ent (ad_spot), fld::classname, QS ("info_player_deathmatch")).ofs ();
		if (ad_spot == G->world.ofs ())
		{
			ad_spot = bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ();
		}
		if (!(ad_spot != G->world.ofs ()))
			goto s489470;
		if (ad_spot == G->ad_lastspawn.ofs ())
		{
			return G->ad_lastspawn;
		}
		ad_pcount = 0.0f;
		RadiusList inRange (E (ad_spot)->origin, 32.0f);
		ad_thing = inRange.next ();
		for (;;)
		{
			frame.loop ();
			if (!ad_thing)
				break;
			if ((float)((int)E (ad_thing)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				ad_pcount = ad_pcount + 1.0f;
			}
			ad_thing = inRange.next ();
		}
		if (!(ad_pcount == 0.0f))
			goto s489470;
		G->ad_lastspawn = Ent (ad_spot);
		return Ent (ad_spot);
	}
	t0 = qc::ad_query_configflag (qk::ad_SVR_SPAWN_BIT1) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = 1.0f;
	}
	else
	{
		ad_start2 = 0.0f;
	}
	t0 = qc::ad_query_configflag (qk::ad_SVR_SPAWN_BIT2) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = ad_start2 + 2.0f;
	}
	t0 = qc::ad_query_configflag (qk::ad_SVR_SPAWN_BIT3) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = ad_start2 + 4.0f;
	}
	if (ad_start2 > 0.0f)
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 Unique Info_Player_Start2 Active\n"));
	}
	ad_runeactive = qc::ad_query_configflag (qk::ad_SVR_RUNE_ALL);
	t1 = ad_start2 > 0.0f;
	if ((ad_runeactive > 0.0f) || t1)
	{
		ad_spot = bi::find (G->world, fld::classname, QS ("info_player_start2")).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!ad_spot)
				break;
			t0 = ad_runeactive > 0.0f;
			if (QI (t0))
			{
				t1 = E (ad_spot)->ad_startspawn2 == 0.0f;
			}
			if (t0 && t1)
			{
				return Ent (ad_spot);
			}
			if (E (ad_spot)->ad_startspawn2 == ad_start2)
			{
				return Ent (ad_spot);
			}
			ad_spot = bi::find (Ent (ad_spot), fld::classname, QS ("info_player_start2")).ofs ();
		}
	}
	ad_spot = bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ();
	if (!ad_spot)
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\337\323\320\301\327\316\335 missing info_player_start!\n"));
	}
	return Ent (ad_spot);
}

// ad/ad_client.qc:877
void ad_Client_LadderSounds (Ent ad_targ)
{
	QCPP_FN (ad_Client_LadderSounds);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	if (qc::ad_query_configflag (qk::ad_SVR_FOOTSTEP) == 1.0f)
	{
		return;
	}
	if (E (E (ad_targ)->ad_entladder)->sounds == 4.0f)
	{
		return;
	}
	float ad_rndsound = qbi::random ();
	float t0 = ad_rndsound < 0.25f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise1.id ();
	}
	if (t0 && QF (t1))
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise1.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	t0 = ad_rndsound < 0.5f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise2.id ();
	}
	if (t0 && QF (t1))
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise2.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	t0 = ad_rndsound < 0.75f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise3.id ();
	}
	if (t0 && QF (t1))
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise3.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	if (E (E (ad_targ)->ad_entladder)->noise4.id ())
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise4.bits ())), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_client.qc:1737
void ad_ClientObituary (Ent ad_targ, Ent ad_attacker)
{
	QCPP_FN (ad_ClientObituary);
	int ad_clientstring = I (77227); // (read before written on a path: the VM's slot)
	int ad_clientstring2 = I (77228); // (read before written on a path: the VM's slot)
	float ad_rnum = qbi::random ();
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (QCPP_SEQ (E (ad_attacker)->classname, QS ("teledeath")))
		{
			bi::bprint (E (ad_targ)->netname);
			bi::bprint (QS (" was telefragged by "));
			bi::bprint (E (E (ad_attacker)->owner)->netname);
			bi::bprint (QS ("\n"));
			E (ad_attacker)->owner.set (&qfields::frags, E (E (ad_attacker)->owner)->frags + 1.0f);
			return;
		}
		if (QCPP_SEQ (E (ad_attacker)->classname, QS ("teledeath2")))
		{
			bi::bprint (QS ("Satan's power deflects "));
			bi::bprint (E (ad_targ)->netname);
			bi::bprint (QS ("'s telefrag\n"));
			ad_targ.set (&qfields::frags, E (ad_targ)->frags - 1.0f);
			return;
		}
		if ((float)((int)E (ad_attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			if (ad_targ == ad_attacker)
			{
				QSETF (ad_attacker, fld::frags, 491127, E (ad_attacker)->frags - 1.0f);
				bi::bprint (E (ad_targ)->netname);
				if ((E (ad_targ)->weapon == 64.0f) && (E (ad_targ)->waterlevel > 1.0f))
				{
					bi::bprint (QS (" discharges into the water.\n"));
					return;
				}
				if (E (ad_targ)->weapon == qk::IT_GRENADE_LAUNCHER)
				{
					bi::bprint (QS (" tries to put the pin back in\n"));
					return;
				}
				bi::bprint (QS (" becomes bored with life\n"));
				return;
			}
			if ((G->teamplay == 2.0f) && (E (ad_targ)->team > 0.0f) && (E (ad_targ)->team == E (ad_attacker)->team))
			{
				if (ad_rnum < 0.25f)
				{
					ad_clientstring = QS (" mows down a teammate\n").id ();
				}
				else if (ad_rnum < 0.5f)
				{
					ad_clientstring = QS (" checks his glasses\n").id ();
				}
				else if (ad_rnum < 0.75f)
				{
					ad_clientstring = QS (" gets a frag for the other team\n").id ();
				}
				else
				{
					ad_clientstring = QS (" loses another friend\n").id ();
				}
				bi::bprint (E (ad_attacker)->netname);
				bi::bprint (Str (ad_clientstring));
				ad_attacker.set (&qfields::frags, E (ad_attacker)->frags - 1.0f);
				return;
			}
			ad_attacker.set (&qfields::frags, E (ad_attacker)->frags + 1.0f);
			ad_rnum = E (ad_attacker)->weapon;
			if (ad_rnum == qk::IT_AXE)
			{
				ad_clientstring = QS (" was ax-murdered by ").id ();
				ad_clientstring2 = QS ("\n").id ();
			}
			if (ad_rnum == qk::IT_SHOTGUN)
			{
				ad_clientstring = QS (" chewed on ").id ();
				ad_clientstring2 = QS ("'s boomstick\n").id ();
			}
			if (ad_rnum == qk::IT_SUPER_SHOTGUN)
			{
				ad_clientstring = QS (" ate 2 loads of ").id ();
				ad_clientstring2 = QS ("'s buckshot\n").id ();
			}
			if (ad_rnum == qk::IT_NAILGUN)
			{
				ad_clientstring = QS (" was nailed by ").id ();
				ad_clientstring2 = QS ("\n").id ();
			}
			if (ad_rnum == qk::IT_SUPER_NAILGUN)
			{
				ad_clientstring = QS (" was punctured by ").id ();
				ad_clientstring2 = QS ("\n").id ();
			}
			if (ad_rnum == qk::IT_GRENADE_LAUNCHER)
			{
				ad_clientstring = QS (" eats ").id ();
				ad_clientstring2 = QS ("'s pineapple\n").id ();
				if (E (ad_targ)->health < -40.0f)
				{
					ad_clientstring = QS (" was gibbed by ").id ();
					ad_clientstring2 = QS ("'s grenade\n").id ();
				}
			}
			if (ad_rnum == qk::IT_ROCKET_LAUNCHER)
			{
				ad_clientstring = QS (" rides ").id ();
				ad_clientstring2 = QS ("'s rocket\n").id ();
				if (E (ad_targ)->health < -40.0f)
				{
					ad_clientstring = QS (" was gibbed by ").id ();
					ad_clientstring2 = QS ("'s rocket\n").id ();
				}
			}
			if (ad_rnum == qk::IT_LIGHTNING)
			{
				ad_clientstring = QS (" accepts ").id ();
				if (E (ad_attacker)->waterlevel > 1.0f)
				{
					ad_clientstring2 = QS ("'s discharge\n").id ();
				}
				else
				{
					ad_clientstring2 = QS ("'s shaft\n").id ();
				}
			}
			bi::bprint (E (ad_targ)->netname);
			bi::bprint (Str (ad_clientstring));
			bi::bprint (E (ad_attacker)->netname);
			bi::bprint (Str (ad_clientstring2));
			return;
		}
		QSETF (ad_targ, fld::frags, 491246, E (ad_targ)->frags - 1.0f);
		bi::bprint (E (ad_targ)->netname);
		if ((E (ad_attacker)->ad_bossflag > 0.0f) || (float)((int)E (ad_attacker)->flags & (int)qk::FL_MONSTER))
		{
			if (QI (QCPP_SNE (E (ad_attacker)->ad_deathstring, QS (""))))
			{
				bi::bprint (E (ad_attacker)->ad_deathstring);
				return;
			}
			bi::bprint (QS (" was killed by Quake!\n"));
			return;
		}
		if ((E (ad_attacker)->solid == qk::SOLID_BSP) && (ad_attacker != G->world))
		{
			bi::bprint (QS (" was squished\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_EXPLO_BOX)
		{
			bi::bprint (QS (" blew up\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_SPIKESHOOTER)
		{
			bi::bprint (QS (" did not stick around\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_GRENADESHOOTER)
		{
			bi::bprint (QS (" was pineappled\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_ROCKETSHOOTER)
		{
			bi::bprint (QS (" was blasted\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_LIGHTSHOOTER)
		{
			bi::bprint (QS (" was struck down\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_GASSHOOTER)
		{
			bi::bprint (QS (" was burnt to a crisp\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_PENDULUM)
		{
			bi::bprint (QS (" was cleaved in two\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_SAWBLADE)
		{
			bi::bprint (QS (" was sliced to pieces\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_FIREBALL)
		{
			bi::bprint (QS (" ate a lavaball\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_TRIGLEVEL)
		{
			bi::bprint (QS (" tried to leave\n"));
			return;
		}
		if (E (ad_targ)->watertype == -3.0f)
		{
			if (qbi::random () < 0.5f)
			{
				bi::bprint (QS (" sleeps with the fishes\n"));
				return;
			}
			bi::bprint (QS (" sucks it down\n"));
			return;
		}
		if (E (ad_targ)->watertype == -4.0f)
		{
			if (qbi::random () < 0.5f)
			{
				bi::bprint (QS (" gulped a load of slime\n"));
				return;
			}
			bi::bprint (QS (" can't exist on slime alone\n"));
			return;
		}
		if (E (ad_targ)->watertype == -5.0f)
		{
			if (E (ad_targ)->health < -15.0f)
			{
				bi::bprint (QS (" burst into flames\n"));
				return;
			}
			if (qbi::random () < 0.5f)
			{
				bi::bprint (QS (" turned into hot slag\n"));
				return;
			}
			bi::bprint (QS (" visits the Volcano God\n"));
			return;
		}
		if (E (ad_targ)->ad_burning != 0.0f)
		{
			bi::bprint (QS (" was burnt to a crisp\n"));
			return;
		}
		if (E (ad_targ)->ad_poisoned != 0.0f)
		{
			bi::bprint (QS (" was poisoned\n"));
			return;
		}
		if (E (ad_targ)->ad_bleeding != 0.0f)
		{
			bi::bprint (QS (" bled to death\n"));
			return;
		}
		if (QCPP_SEQ (E (ad_targ)->deathtype, QS ("loadingevil")))
		{
			ad_targ.set (&qfields::deathtype, game::Str {});
			bi::bprint (QS (" is too EVIL to live again!\n"));
			return;
		}
		if (QCPP_SEQ (E (ad_targ)->deathtype, QS ("falling")))
		{
			ad_targ.set (&qfields::deathtype, game::Str {});
			bi::bprint (QS (" fell to his death\n"));
			return;
		}
		if (E (ad_targ)->ad_touchedvoid != 0.0f)
		{
			ad_targ.set (&qfields::deathtype, game::Str {});
			bi::bprint (QS (" touched the void\n"));
			return;
		}
		bi::bprint (QS (" is dead Jim!\n"));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
