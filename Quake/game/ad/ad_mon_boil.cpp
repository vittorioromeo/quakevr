// ad_mon_boil.cpp -- the game code of QuakeC's ad/ad_mon_boil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_boil.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_boil.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "../vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_enemytarget = 3376;
constexpr int dmg = 518;
constexpr int angles_y = 20;
constexpr int movedir_y = 97;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_boil_stand1 = 13017;
constexpr int ad_boil_stand2 = 13018;
constexpr int ad_boil_stand3 = 13019;
constexpr int ad_boil_stand4 = 13020;
constexpr int ad_boil_stand5 = 13021;
constexpr int ad_boil_stand6 = 13022;
constexpr int ad_boil_stand7 = 13023;
constexpr int ad_boil_stand8 = 13024;
constexpr int ad_boil_stand9 = 13025;
constexpr int ad_boil_stand10 = 13026;
constexpr int ad_boil_stand11 = 13027;
constexpr int ad_boil_stand12 = 13028;
constexpr int ad_boil_stand13 = 13029;
constexpr int ad_boil_stand14 = 13030;
constexpr int ad_boil_stand15 = 13031;
constexpr int ad_boil_stand16 = 13032;
constexpr int ad_boil_walk1 = 13033;
constexpr int ad_boil_walk2 = 13034;
constexpr int ad_boil_walk3 = 13035;
constexpr int ad_boil_walk4 = 13036;
constexpr int ad_boil_walk5 = 13037;
constexpr int ad_boil_walk6 = 13038;
constexpr int ad_boil_walk7 = 13039;
constexpr int ad_boil_walk8 = 13040;
constexpr int ad_boil_walk9 = 13041;
constexpr int ad_boil_walk10 = 13042;
constexpr int ad_boil_walk11 = 13043;
constexpr int ad_boil_walk12 = 13044;
constexpr int ad_boil_walk13 = 13045;
constexpr int ad_boil_walk14 = 13046;
constexpr int ad_boil_walk15 = 13047;
constexpr int ad_boil_walk16 = 13048;
constexpr int ad_boil_run1 = 13049;
constexpr int ad_boil_run2 = 13050;
constexpr int ad_boil_run3 = 13051;
constexpr int ad_boil_run4 = 13052;
constexpr int ad_boil_run5 = 13053;
constexpr int ad_boil_run6 = 13054;
constexpr int ad_boil_run7 = 13055;
constexpr int ad_boil_run8 = 13056;
constexpr int ad_boil_expl1 = 13057;
constexpr int ad_boil_expl2 = 13058;
constexpr int ad_boil_expl3 = 13059;
constexpr int ad_boil_expl4 = 13060;
constexpr int ad_boil_expl5 = 13061;
constexpr int ad_boil_expl6 = 13062;
constexpr int ad_boil_expl7 = 13063;
constexpr int ad_boil_expl8 = 13064;
constexpr int ad_boil_expl9 = 13065;
constexpr int ad_boil_suicide = 13066;
constexpr int ad_boil_checktarget = 13067;
constexpr int ad_boil_squirtblood = 13068;
constexpr int ad_boil_hoba1 = 13069;
constexpr int ad_boil_hoba2 = 13070;
constexpr int ad_boil_hoba3 = 13071;
constexpr int ad_boil_hoba4 = 13072;
constexpr int ad_boil_HexpA1 = 13073;
constexpr int ad_boil_HexpA2 = 13074;
constexpr int ad_boil_HexpA3 = 13075;
constexpr int ad_boil_HexpA4 = 13076;
constexpr int ad_boil_HexpA5 = 13077;
constexpr int ad_boil_HexpA6 = 13078;
constexpr int ad_boil_HexpA7 = 13079;
constexpr int ad_boil_HexpA8 = 13080;
constexpr int ad_boil_HexpA9 = 13081;
constexpr int ad_boil_hobb1 = 13082;
constexpr int ad_boil_hobb2 = 13083;
constexpr int ad_boil_hobb3 = 13084;
constexpr int ad_boil_hobb4 = 13085;
constexpr int ad_boil_HexpB1 = 13086;
constexpr int ad_boil_HexpB2 = 13087;
constexpr int ad_boil_HexpB3 = 13088;
constexpr int ad_boil_HexpB4 = 13089;
constexpr int ad_boil_HexpB5 = 13090;
constexpr int ad_boil_HexpB6 = 13091;
constexpr int ad_boil_HexpB7 = 13092;
constexpr int ad_boil_HexpB8 = 13093;
constexpr int ad_boil_HexpB9 = 13094;
constexpr int ad_boil_pain = 13095;
constexpr int ad_boil_explode = 13096;
constexpr int ad_boil_die = 13097;
constexpr int ad_monster_boil = 13098;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_mon_boil_mdl {68868}; // "progs/mon_boil.mdl"
constexpr game::StrImm was_blown_away_by_a_boil {68872}; // " was blown away by a Boil\n"
constexpr game::StrImm zombie_boil_explode_wav {68867}; // "zombie/boil_explode.wav"
constexpr game::StrImm zombie_boil_idle1_wav {68869}; // "zombie/boil_idle1.wav"
constexpr game::StrImm zombie_boil_idle2_wav {68870}; // "zombie/boil_idle2.wav"
constexpr game::StrImm zombie_boil_sight_wav {68871}; // "zombie/boil_sight.wav"
constexpr game::StrImm zombie_boil_squirt_wav {68866}; // "zombie/boil_squirt.wav"
constexpr game::StrImm zombie_boil_windup_wav {68865}; // "zombie/boil_windup.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_boil.qc:87
static void ad_boil_expl1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_boil_expl1 = [ $explode1, ad_boil_expl2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// sound (self, ad_CHAN_VOICE, "zombie/boil_windup.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_boil_windup_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_boil.qc:104
void ad_boil_suicide ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_suicide);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;
	game::self ().set (&qfields::use, G->ad_SUB_Null);
	// ad_T_Damage (self, self, self.enemy, self.health+1, ad_NOARMOR);
	qc::ad_T_Damage (G->self, G->self, Ent (QI (E (G->self)->enemy.bits ())), E (G->self)->health + 1.0f, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_boil.qc:113
void ad_boil_checktarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_checktarget);
	int ad_client;
	// self.enemy = self.goalentity = world;
	game::self ().set (&qfields::goalentity, G->world);
	game::self ().set (&qfields::enemy, G->world);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		QCPP_DONE ();
		return;
	}
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		QCPP_DONE ();
		return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		QCPP_DONE ();
		return;
	}
	// ad_client = checkclient ();
	ad_client = bi::checkclient ().ofs ();
	// if (!ad_client) return ad_FALSE;
	if (!ad_client)
	{
		I (OFS_RETURN) = I (616);
		return;
	}
	// if (!(ad_client.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_DONE ();
		return;
	}
	// if (ad_client.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E (ad_client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QCPP_DONE ();
		return;
	}
	// if (ad_client.items & ad_IT_INVISIBILITY) return;
	if ((float)((int)E (ad_client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		QCPP_DONE ();
		return;
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (ad_client));
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		QCPP_DONE ();
		return;
	}
	// self.enemy = ad_client;
	game::self ().set (&qfields::enemy, Ent (ad_client));
	// self.ad_enemydist = ad_range_distance(ad_client, ad_FALSE);
	F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (ad_client), G->cVR_OffHand);
	game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
	// if (self.ad_enemydist < self.t_width) self.ad_th_melee();
	if (E (G->self)->ad_enemydist < E (G->self)->t_width)
	{
		QCALLD (E (G->self)->ad_th_melee);
	}
	// };
	QCPP_DONE ();
	return;
}

// ad/ad_mon_boil.qc:147
void ad_boil_squirtblood (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_squirtblood);
	float t0;
	// if (self.waitmin < time) {
	if (self->waitmin < G->time)
	{
		// self.waitmin = time + self.wait + random() * self.wait;
		t0 = G->time + self->wait;
		F (OFS_RETURN) = qbi::random ();
		t0 = t0 + (F (OFS_RETURN) * self->wait);
		self.set (&qfields::waitmin, t0);
		// sound (self, ad_CHAN_WEAPON, "zombie/boil_squirt.wav", 1, ad_ATTN_IDLE);
		qc::sound (self, G->TRUE_, qstr::zombie_boil_squirt_wav, 1.0f, G->VR_ATT_DAGGER_);
		// ad_SpawnProjectileMeat(self,self.origin,self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		qc::ad_SpawnProjectileMeat (self,
		                            self->origin,
		                            self->ad_brkvelbase.x,
		                            self->ad_brkvelbase.y,
		                            self->ad_brkvelbase.z);
		// if (random() < 0.25) ad_SpawnProjectileMeat(self,self.origin,self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		t0 = qbi::random () < 0.25f;
		if (QI (t0))
		{
			qc::ad_SpawnProjectileMeat (self,
			                            self->origin,
			                            self->ad_brkvelbase.x,
			                            self->ad_brkvelbase.y,
			                            self->ad_brkvelbase.z);
		}
		// };
	}
}

// ad/ad_mon_boil.qc:159
static void ad_boil_hoba1_act (Ent)
{
	QCPP_VM ();
	// void() ad_boil_hoba1 = [ $hobA1, ad_boil_hoba2 ] {
	float t0, t1;
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
	// ad_monster_idle_sound();ad_boil_squirtblood();ad_boil_checktarget();
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_boil_squirtblood (game::self ());
	qc::ad_boil_checktarget ();
	// };
}

// ad/ad_mon_boil.qc:164
static void ad_boil_hoba3_act (Ent)
{
	QCPP_VM ();
	// void() ad_boil_hoba3 = [ $hobA3, ad_boil_hoba4 ] {
	float t0, t1;
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
	// ad_boil_checktarget();};
	qc::ad_boil_checktarget ();
}

// ad/ad_mon_boil.qc:182
static void ad_boil_hobb1_act (Ent)
{
	QCPP_VM ();
	// void() ad_boil_hobb1 = [ $hobB1, ad_boil_hobb2 ] {
	float t0, t1;
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
	// ad_monster_idle_sound();ad_boil_squirtblood();ad_boil_checktarget();
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_boil_squirtblood (game::self ());
	qc::ad_boil_checktarget ();
	// };
}

// ad/ad_mon_boil.qc:187
static void ad_boil_hobb3_act (Ent)
{
	QCPP_VM ();
	// void() ad_boil_hobb3 = [ $hobB3, ad_boil_hobb4 ] {
	float t0, t1;
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
	// ad_boil_checktarget();};
	qc::ad_boil_checktarget ();
}

// ad/ad_mon_boil.qc:208
void ad_boil_pain (Ent self, Ent, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_pain);
	bool t0;
	// ad_SpawnProjectileSmoke(self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
	qc::ad_SpawnProjectileSmoke (self->origin, self->ad_brkvelbase.x, self->ad_brkvelbase.y, self->ad_brkvelbase.z);
	// ad_SpawnProjectileMeat(self,self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
	qc::ad_SpawnProjectileMeat (self, self->origin, self->ad_brkvelbase.x, self->ad_brkvelbase.y, self->ad_brkvelbase.z);
	// if (random() < 0.5) {
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		// ad_SpawnProjectileSmoke(self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		qc::ad_SpawnProjectileSmoke (self->origin, self->ad_brkvelbase.x, self->ad_brkvelbase.y, self->ad_brkvelbase.z);
		// ad_SpawnProjectileMeat(self,self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		qc::ad_SpawnProjectileMeat (self,
		                            self->origin,
		                            self->ad_brkvelbase.x,
		                            self->ad_brkvelbase.y,
		                            self->ad_brkvelbase.z);
	}
	// return;
}

// ad/ad_mon_boil.qc:223
void ad_boil_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_explode);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0, v1;
	// self.ad_enemytarget = findradius(self.origin, self.ad_death_dmg+40);
	// (Listed first, as ad_T_RadiusDamage's: what blows up at once here, a loose fuel tank or id1's own box, links .chain
	// anew. AD's boxes burst a moment later, so AD's boil never lost a victim to one.)
	RadiusList victims (E (G->self)->origin, E (G->self)->ad_death_dmg + 40.0f);
	game::self ().set (&qfields::ad_enemytarget, Ent (victims.next ()));
	// while(self.ad_enemytarget) {
	for (;;)
	{
		frame.loop ();
		if (!E (G->self)->ad_enemytarget)
			break;
		// if (self.ad_enemytarget != world && self.ad_enemytarget != self && self.ad_enemytarget.ad_bossflag == 0) {
		t0 = E (G->self)->ad_enemytarget != G->world;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_enemytarget != G->self);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (E (G->self)->ad_enemytarget)->ad_bossflag == 0.0f);
		}
		if (t0 && QF (t1))
		{
			// if (ad_ai_foundbreakable(self.enemy, self.ad_enemytarget,ad_TRUE) &&
			t0 = qc::ad_ai_foundbreakable (Ent (QI (E (G->self)->enemy.bits ())),
			                               Ent (QI (E (G->self)->ad_enemytarget.bits ())),
			                               G->TRUE_);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				// self.ad_enemytarget.ad_brktrigmissile != 0) {
				t1 = QI (E (E (G->self)->ad_enemytarget)->ad_brktrigmissile != 0.0f);
			}
			if (t0 && QF (t1))
			{
				// ad_trigger_ent(self.ad_enemytarget, self.enemy);
				qc::ad_trigger_ent (Ent (QI (E (G->self)->ad_enemytarget.bits ())), Ent (QI (E (G->self)->enemy.bits ())));
				// else {
				// if (self.ad_enemytarget.takedamage > 0 && self.ad_enemytarget.ad_noradiusdmg == 0) {
			}
			else
			{
				t0 = E (E (G->self)->ad_enemytarget)->takedamage > 0.0f;
				if (QI (t0))
				{
					t1 = QI (E (E (G->self)->ad_enemytarget)->ad_noradiusdmg == 0.0f);
				}
				if (t0 && QF (t1))
				{
					// if (self.ad_enemytarget.flags & ad_FL_MONSTER)
					if ((float)((int)E (E (G->self)->ad_enemytarget)->flags & (int)G->FL_MONSTER_) != 0.0f)
					{
						// self.dmg = self.ad_death_dmg * self.ad_infightextra;
						t0 = E (G->self)->ad_death_dmg * E (G->self)->ad_infightextra;
						t1 = QCPP_ADDRESS (G->self, fld::dmg, 550719);
						QCPP_STOREP (t1, QI (t0));
						// else {
						// self.pos1 = self.ad_enemytarget.origin + (self.ad_enemytarget.mins + self.ad_enemytarget.maxs)*0.5;
					}
					else
					{
						v0 = E (E (G->self)->ad_enemytarget)->origin;
						v1 = E (E (G->self)->ad_enemytarget)->mins;
						v0 = v0 + ((v1 + E (E (G->self)->ad_enemytarget)->maxs) * 0.5f);
						game::self ().set (&qfields::pos1, v0);
						// self.dmg = 0.5*vlen (self.origin - self.pos1);
						t0 = 0.5f * qbi::vlen (E (G->self)->origin - E (G->self)->pos1);
						game::self ().set (&qfields::dmg, t0);
						// if (self.dmg < 0) self.dmg = 0;
						if (E (G->self)->dmg < 0.0f)
						{
							game::self ().set (&qfields::dmg, 0.0f);
						}
						// self.dmg = self.ad_death_dmg - self.dmg;
						t0 = E (G->self)->ad_death_dmg - E (G->self)->dmg;
						t1 = QCPP_ADDRESS (G->self, fld::dmg, 550748);
						QCPP_STOREP (t1, QI (t0));
						// if (self.dmg > 0 && self.ad_enemytarget.health > 0) {
					}
					t0 = E (G->self)->dmg > 0.0f;
					if (QI (t0))
					{
						t1 = QI (E (E (G->self)->ad_enemytarget)->health > 0.0f);
					}
					if (t0 && QF (t1))
					{
						// if (ad_CanDamage (self.ad_enemytarget, self))
						t0 = qc::ad_CanDamage (Ent (QI (E (G->self)->ad_enemytarget.bits ())), G->self) != 0.0f;
						if (QI (t0))
						{
							// ad_T_Damage (self.ad_enemytarget, self, self.enemy, self.dmg, ad_DAMARMOR);
							qc::ad_T_Damage (Ent (QI (E (G->self)->ad_enemytarget.bits ())),
							                 G->self,
							                 Ent (QI (E (G->self)->enemy.bits ())),
							                 E (G->self)->dmg,
							                 G->TRUE_);
						}
						// if (self.dmg > 0 && self.ad_poisonous == ad_TRUE) ad_PoisonDeBuff(self.ad_enemytarget);
						t0 = E (G->self)->dmg > 0.0f;
						if (QI (t0))
						{
							t1 = QI (E (G->self)->ad_poisonous == G->TRUE_);
						}
						if (t0 && QF (t1))
						{
							qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->ad_enemytarget.bits ())));
						}
						// self.ad_enemytarget = self.ad_enemytarget.chain;
					}
				}
			}
		}
		game::self ().set (&qfields::ad_enemytarget, Ent (victims.next ()));
	}
	// }
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
		qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		// WriteByte (ad_MSG_BROADCAST, 51);
		qc::WriteByte (to::everyoneLossy (), 51.0f);
		// WriteByte (ad_MSG_BROADCAST, 8);
		qc::WriteByte (to::everyoneLossy (), 8.0f);
		// else {
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		// if (self.healamount > 0) ad_DropHealthpack();
	}
	if (E (G->self)->healamount > 0.0f)
	{
		qc::ad_DropHealthpack (game::self ());
	}
	// };
}

// ad/ad_mon_boil.qc:327
void ad_boil_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_die);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound (self, ad_CHAN_AUTO, "zombie/boil_explode.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->cVR_OffHand, qstr::zombie_boil_explode_wav, 1.0f, G->TRUE_);
	// self.think = ad_boil_explode;
	game::self ().set (&qfields::think, G->ad_boil_explode);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_boil.qc:345
void ad_monster_boil ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_boil);
	const Ent self = game::self ();
	float t0, t1;
	glm::vec3 v0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_boil.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_boil_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// self.ad_idle_sound = "zombie/boil_idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::zombie_boil_idle1_wav);
	// self.ad_idle_sound2 = "zombie/boil_idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::zombie_boil_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// self.ad_sight_sound = "zombie/boil_sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::zombie_boil_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = ad_SOUND_EMPTY;
	self.set (&qfields::ad_pain_sound, game::Str (G->ad_SOUND_EMPTY));
	// precache_sound ("zombie/boil_squirt.wav");
	bi::precache_sound (qstr::zombie_boil_squirt_wav);
	// precache_sound ("zombie/boil_windup.wav");
	bi::precache_sound (qstr::zombie_boil_windup_wav);
	// precache_sound ("zombie/boil_explode.wav");
	bi::precache_sound (qstr::zombie_boil_explode_wav);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// if (self.healamount > 0) ad_CacheHealthpacks();
	if (self->healamount > 0.0f)
	{
		qc::ad_CacheHealthpacks ();
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 40;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 40.0f);
	}
	// self.ad_gibhealth = -60;    // Never used
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // In one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;    // Has gib splash
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Tiny feet
	self.set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_gibondeath = ad_TRUE;    // Always blow up!
	self.set (&qfields::ad_gibondeath, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_BOIL;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, G->VR_PROP_BREAK_HEALTH_);
	}
	// if (self.ad_infightextra < 1) self.ad_infightextra = 16;
	if (self->ad_infightextra < 1.0f)
	{
		self.set (&qfields::ad_infightextra, 16.0f);
	}
	// self.ad_attack_instant = 1;   // Start moving right away
	self.set (&qfields::ad_attack_instant, 1.0f);
	// self.ad_deathstring = " was blown away by a Boil\n";
	self.set (&qfields::ad_deathstring, qstr::was_blown_away_by_a_boil);
	// if (self.wait < 1) self.wait = 4;
	if (self->wait < 1.0f)
	{
		self.set (&qfields::wait, 4.0f);
	}
	// self.waitmin = time + self.wait + random() * self.wait;
	t0 = G->time + self->wait;
	F (OFS_RETURN) = qbi::random ();
	t0 = t0 + (F (OFS_RETURN) * self->wait);
	self.set (&qfields::waitmin, t0);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI (self->ad_exactskin))
	{
		self.set (&qfields::ad_randomskin, 4.0f);
	}
	// self.ad_brkvelbase = '200 50 150';
	self.set (&qfields::ad_brkvelbase, glm::vec3 (200.0f, 50.0f, 150.0f));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_BoilCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_BoilCheckAttack);
	// self.ad_th_pain = ad_boil_pain;
	self.set (&qfields::ad_th_pain, G->ad_boil_pain);
	// self.ad_th_die = ad_boil_die;
	self.set (&qfields::ad_th_die, G->ad_boil_die);
	// self.ad_classtype = ad_CT_MONBOIL;
	self.set (&qfields::ad_classtype, G->ad_CT_MONBOIL);
	// self.ad_classgroup = ad_CG_SPAWN;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPAWN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ( ad_MON_BOIL_HOBBLED | ad_MON_BOIL_HANGING)) {
	if ((float)((int)self->spawnflags & (int)6.0f) != 0.0f)
	{
		// if (random() < 0.5) {
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_boil_hoba1;
			self.set (&qfields::ad_th_run, G->ad_boil_hoba1);
			self.set (&qfields::ad_th_walk, G->ad_boil_hoba1);
			self.set (&qfields::ad_th_stand, G->ad_boil_hoba1);
			// self.ad_th_melee = ad_boil_HexpA1;
			self.set (&qfields::ad_th_melee, G->ad_boil_HexpA1);
			// else {
			// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_boil_hobb1;
		}
		else
		{
			self.set (&qfields::ad_th_run, G->ad_boil_hobb1);
			self.set (&qfields::ad_th_walk, G->ad_boil_hobb1);
			self.set (&qfields::ad_th_stand, G->ad_boil_hobb1);
			// self.ad_th_melee = ad_boil_HexpB1;
			self.set (&qfields::ad_th_melee, G->ad_boil_HexpB1);
			// self.ad_movespeed = -1;
		}
		self.set (&qfields::ad_movespeed, -1.0f);
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SPAWN_ANGRY);
		t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
		self.set (&qfields::spawnflags, t0);
		// self.ad_angrytarget = "";
		self.set (&qfields::ad_angrytarget, qstr::empty);
		// self.ad_think1 = ad_boil_suicide;
		self.set (&qfields::ad_think1, G->ad_boil_suicide);
		// self.ad_sight_sound = ad_SOUND_EMPTY;
		self.set (&qfields::ad_sight_sound, game::Str (G->ad_SOUND_EMPTY));
		// if (self.t_width < 1) self.t_width = ad_MONAI_HOBBLEBOIL;
		if (self->t_width < 1.0f)
		{
			self.set (&qfields::t_width, G->TOOCLOSE_CHARMER_DISTANCE_);
		}
		// if (self.spawnflags & ad_MON_BOIL_HANGING) {
	}
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.angles_y < 0) self.angles_y = 360;
		if (self->angles.y < 0.0f)
		{
			QSETF (G->self, fld::angles_y, 551010, 360.0f);
		}
		// self.movedir = '0 0 0';
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.movedir_y = ad_anglemod(self.angles_y + 180);
		F (OFS_RETURN) = qc::ad_anglemod (self->angles.y + 180.0f);
		QSETF (G->self, fld::movedir_y, 551017, F (OFS_RETURN));
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// self.angles = self.movedir + vectoangles(v_up);
		v0 = self->movedir;
		v0 = v0 + bi::vectoangles (G->v_up);
		self.set (&qfields::angles, v0);
		// self.origin = self.origin + v_forward*10;
		self.set (&qfields::origin, self->origin + (G->v_forward * 10.0f));
		// self.ad_classmove = ad_MON_MOVEFLY;
		self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
		// self.flags = self.flags | ad_FL_FLY;
		self.set (&qfields::flags, (float)((int)self->flags | (int)G->TRUE_));
		// self.ad_brkvelbase = '100 50 150';
		self.set (&qfields::ad_brkvelbase, glm::vec3 (100.0f, 50.0f, 150.0f));
		// else if (self.spawnflags & ad_MON_BOIL_HOBBLED) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.angles_y < 0) self.angles_y = rint(random()*360);
		if (self->angles.y < 0.0f)
		{
			F (OFS_RETURN) = qbi::rint (qbi::random () * 360.0f);
			QSETF (G->self, fld::angles_y, 551051, F (OFS_RETURN));
		}
		// self.ad_brkvelbase = '100 300 100';
		self.set (&qfields::ad_brkvelbase, glm::vec3 (100.0f, 300.0f, 100.0f));
		// else {
		// if (self.t_width < 1) self.t_width = ad_MONAI_MELEEBOIL;
	}
	else
	{
		if (self->t_width < 1.0f)
		{
			self.set (&qfields::t_width, G->VR_TD_FROM_);
		}
		// self.ad_th_stand = ad_boil_stand1;
		self.set (&qfields::ad_th_stand, G->ad_boil_stand1);
		// self.ad_th_walk = ad_boil_walk1;
		self.set (&qfields::ad_th_walk, G->ad_boil_walk1);
		// self.ad_th_run = ad_boil_run1;
		self.set (&qfields::ad_th_run, G->ad_boil_run1);
		// self.ad_th_melee = ad_boil_expl1;
		self.set (&qfields::ad_th_melee, G->ad_boil_expl1);
		// if (self.ad_randomized > 0) {
	}
	if (self->ad_randomized > 0.0f)
	{
		// self.nextthink = time + 0.1 + (random()*0.2);
		t0 = G->time + 0.100000001f;
		t1 = qbi::random () * 0.200000003f;
		t0 = t0 + t1;
		self.set (&qfields::nextthink, t0);
		// self.think = ad_monster_start;
		self.set (&qfields::think, G->ad_monster_start);
		// };
		return;
	}
	// else ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_boil[] = {
	// ad/ad_mon_boil.qc:25
	{fnum::ad_boil_stand1, 0, fnum::ad_boil_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_boil_stand2, 1, fnum::ad_boil_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_boil_stand3, 2, fnum::ad_boil_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_boil_stand4, 3, fnum::ad_boil_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_boil_stand5, 4, fnum::ad_boil_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_boil_stand6, 5, fnum::ad_boil_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_boil_stand7, 6, fnum::ad_boil_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_boil_stand8, 7, fnum::ad_boil_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_boil_stand9, 8, fnum::ad_boil_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_boil_stand10, 9, fnum::ad_boil_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand10
	{fnum::ad_boil_stand11, 10, fnum::ad_boil_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_boil_stand12, 11, fnum::ad_boil_stand13, [] (Ent) { qc::ad_ai_stand (); }}, // $stand12
	{fnum::ad_boil_stand13, 12, fnum::ad_boil_stand14, [] (Ent) { qc::ad_ai_stand (); }}, // $stand13
	{fnum::ad_boil_stand14, 13, fnum::ad_boil_stand15, [] (Ent) { qc::ad_ai_stand (); }}, // $stand14
	{fnum::ad_boil_stand15, 14, fnum::ad_boil_stand16, [] (Ent) { qc::ad_ai_stand (); }}, // $stand15
	{fnum::ad_boil_stand16, 15, fnum::ad_boil_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand16

	// ad/ad_mon_boil.qc:43
	{fnum::ad_boil_walk1, 16, fnum::ad_boil_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (0.0f); }}, // $walk1
	{fnum::ad_boil_walk2, 17, fnum::ad_boil_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->TRUE_); qc::ad_ai_walk (3.0f); }}, // $walk2
	{fnum::ad_boil_walk3, 18, fnum::ad_boil_walk4, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk3
	{fnum::ad_boil_walk4, 19, fnum::ad_boil_walk5, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk4
	{fnum::ad_boil_walk5, 20, fnum::ad_boil_walk6, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk5
	{fnum::ad_boil_walk6, 21, fnum::ad_boil_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_boil_walk7, 22, fnum::ad_boil_walk8, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk7
	{fnum::ad_boil_walk8, 23, fnum::ad_boil_walk9, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk8
	{fnum::ad_boil_walk9, 24, fnum::ad_boil_walk10, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk9
	{fnum::ad_boil_walk10, 25, fnum::ad_boil_walk11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->TRUE_); qc::ad_ai_walk (3.0f); }}, // $walk10
	{fnum::ad_boil_walk11, 26, fnum::ad_boil_walk12, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk11
	{fnum::ad_boil_walk12, 27, fnum::ad_boil_walk13, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk12
	{fnum::ad_boil_walk13, 28, fnum::ad_boil_walk14, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk13
	{fnum::ad_boil_walk14, 29, fnum::ad_boil_walk15, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk14
	{fnum::ad_boil_walk15, 30, fnum::ad_boil_walk16, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk15
	{fnum::ad_boil_walk16, 31, fnum::ad_boil_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk16

	// ad/ad_mon_boil.qc:75
	{fnum::ad_boil_run1, 32, fnum::ad_boil_run2, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->TRUE_); qc::ad_ai_run (4.0f); }}, // $run1
	{fnum::ad_boil_run2, 33, fnum::ad_boil_run3, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (16.0f); }}, // $run2
	{fnum::ad_boil_run3, 34, fnum::ad_boil_run4, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $run3
	{fnum::ad_boil_run4, 35, fnum::ad_boil_run5, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $run4
	{fnum::ad_boil_run5, 36, fnum::ad_boil_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->TRUE_); qc::ad_ai_run (4.0f); }}, // $run5
	{fnum::ad_boil_run6, 37, fnum::ad_boil_run7, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run6
	{fnum::ad_boil_run7, 38, fnum::ad_boil_run8, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $run7
	{fnum::ad_boil_run8, 39, fnum::ad_boil_run1, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $run8

	// ad/ad_mon_boil.qc:87
	{fnum::ad_boil_expl1, 40, fnum::ad_boil_expl2, ad_boil_expl1_act}, // $explode1
	{fnum::ad_boil_expl2, 41, fnum::ad_boil_expl3, [] (Ent self) { qc::ad_ai_face (self); }}, // $explode2
	{fnum::ad_boil_expl3, 42, fnum::ad_boil_expl4, [] (Ent self) { qc::ad_ai_face (self); }}, // $explode3
	{fnum::ad_boil_expl4, 43, fnum::ad_boil_expl5, [] (Ent self) { qc::ad_ai_face (self); }}, // $explode4
	{fnum::ad_boil_expl5, 44, fnum::ad_boil_expl6, [] (Ent self) { qc::ad_ai_face (self); }}, // $explode5
	{fnum::ad_boil_expl6, 45, fnum::ad_boil_expl7, [] (Ent self) { qc::ad_ai_face (self); }}, // $explode6
	{fnum::ad_boil_expl7, 46, fnum::ad_boil_expl8, [] (Ent self) { qc::ad_ai_face (self); }}, // $explode7
	{fnum::ad_boil_expl8, 47, fnum::ad_boil_expl9, [] (Ent self) { qc::ad_ai_face (self); }}, // $explode8
	{fnum::ad_boil_expl9, 48, fnum::ad_boil_expl9, [] (Ent) { QCPP_VM (); qc::ad_T_Damage (G->self, G->self, G->self, E (G->self)->health + 1.0f, G->VR_ATT_DAGGER_); }}, // $explode9

	// ad/ad_mon_boil.qc:159
	{fnum::ad_boil_hoba1, 49, fnum::ad_boil_hoba2, ad_boil_hoba1_act}, // $hobA1
	{fnum::ad_boil_hoba2, 50, fnum::ad_boil_hoba3, [] (Ent) { QCPP_VM (); QCPP_CALL (550549, 0, qct::ad_boil_checktarget); }}, // $hobA2
	{fnum::ad_boil_hoba3, 51, fnum::ad_boil_hoba4, ad_boil_hoba3_act}, // $hobA3
	{fnum::ad_boil_hoba4, 50, fnum::ad_boil_hoba1, [] (Ent) { QCPP_VM (); QCPP_CALL (550561, 0, qct::ad_boil_checktarget); }}, // $hobA2

	// ad/ad_mon_boil.qc:170
	{fnum::ad_boil_HexpA1, 50, fnum::ad_boil_HexpA2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_boil_windup_wav, 1.0f, G->TRUE_); }}, // $hobA2
	{fnum::ad_boil_HexpA2, 51, fnum::ad_boil_HexpA3}, // $hobA3
	{fnum::ad_boil_HexpA3, 52, fnum::ad_boil_HexpA4}, // $hobA4
	{fnum::ad_boil_HexpA4, 53, fnum::ad_boil_HexpA5}, // $hobA5
	{fnum::ad_boil_HexpA5, 54, fnum::ad_boil_HexpA6}, // $hobA6
	{fnum::ad_boil_HexpA6, 55, fnum::ad_boil_HexpA7}, // $hobA7
	{fnum::ad_boil_HexpA7, 56, fnum::ad_boil_HexpA8}, // $hobA8
	{fnum::ad_boil_HexpA8, 57, fnum::ad_boil_HexpA9}, // $hobA9
	{fnum::ad_boil_HexpA9, 58, fnum::ad_boil_HexpA9, [] (Ent) { qc::ad_boil_suicide (); }}, // $hobA10

	// ad/ad_mon_boil.qc:182
	{fnum::ad_boil_hobb1, 59, fnum::ad_boil_hobb2, ad_boil_hobb1_act}, // $hobB1
	{fnum::ad_boil_hobb2, 60, fnum::ad_boil_hobb3, [] (Ent) { QCPP_VM (); QCPP_CALL (550600, 0, qct::ad_boil_checktarget); }}, // $hobB2
	{fnum::ad_boil_hobb3, 61, fnum::ad_boil_hobb4, ad_boil_hobb3_act}, // $hobB3
	{fnum::ad_boil_hobb4, 60, fnum::ad_boil_hobb1, [] (Ent) { QCPP_VM (); QCPP_CALL (550612, 0, qct::ad_boil_checktarget); }}, // $hobB2

	// ad/ad_mon_boil.qc:193
	{fnum::ad_boil_HexpB1, 60, fnum::ad_boil_HexpB2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_boil_windup_wav, 1.0f, G->TRUE_); }}, // $hobB2
	{fnum::ad_boil_HexpB2, 61, fnum::ad_boil_HexpB3}, // $hobB3
	{fnum::ad_boil_HexpB3, 62, fnum::ad_boil_HexpB4}, // $hobB4
	{fnum::ad_boil_HexpB4, 63, fnum::ad_boil_HexpB5}, // $hobB5
	{fnum::ad_boil_HexpB5, 64, fnum::ad_boil_HexpB6}, // $hobB6
	{fnum::ad_boil_HexpB6, 65, fnum::ad_boil_HexpB7}, // $hobB7
	{fnum::ad_boil_HexpB7, 66, fnum::ad_boil_HexpB8}, // $hobB8
	{fnum::ad_boil_HexpB8, 67, fnum::ad_boil_HexpB9}, // $hobB9
	{fnum::ad_boil_HexpB9, 68, fnum::ad_boil_HexpB9, [] (Ent) { qc::ad_boil_suicide (); }}, // $hobB10
};
// clang-format on
extern const game::FrameTable ad_mon_boil_frames {frames_ad_mon_boil, (int)Q_COUNTOF (frames_ad_mon_boil)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_boil_suicide ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_suicide ();
	QCPP_DONEG ();
}
void ad_boil_checktarget ()
{
	qc::ad_boil_checktarget ();
}
void ad_boil_squirtblood ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_squirtblood (game::self ());
	QCPP_DONEG ();
}
void ad_boil_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_boil_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_explode ();
	QCPP_DONEG ();
}
void ad_boil_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_die ();
	QCPP_DONEG ();
}
void ad_monster_boil ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_boil ();
	QCPP_DONEG ();
}
} // namespace qct
