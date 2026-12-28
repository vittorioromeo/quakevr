// ad_ai_gibs.cpp -- the game code of QuakeC's ad/ad_ai_gibs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_ai_gibs.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_gibblast.h"

namespace
{
namespace fld
{
constexpr int oldorigin = 13;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int angles_y = 20;
constexpr int oldorigin_y = 14;
constexpr int oldorigin_z = 15;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_precache_stonegibs = 10078;
constexpr int ad_precache_poisongibs = 10079;
constexpr int ad_precache_bloodgibs = 10080;
constexpr int ad_check_gibsound = 10081;
constexpr int ad_DPP_blood_trail = 10082;
constexpr int ad_DirectionForDamage = 10083;
constexpr int ad_RemoveGib = 10084;
constexpr int ad_CheckFloorGib = 10085;
constexpr int ad_TouchGib = 10086;
constexpr int ad_ThrowGib = 10087;
constexpr int ad_monster_ThrowGib = 10088;
constexpr int ad_monster_check_gib = 10089;
constexpr int ad_monster_flrbody_gib = 10090;
constexpr int ad_model_fade = 9780;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cannot_add_particle_trail_to_player {67575}; // "..... Cannot add particle trail to player!\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm item_gib {67576}; // "item_gib"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_ai_gibs.qc:131
void ad_precache_stonegibs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_precache_stonegibs);
	G->ad_gibstone = 1.0f;
	// New gib - arm/leg
	bi::precache_model (Str (G->ad_GIB1_STONE));
	// New gib - body
	bi::precache_model (Str (G->ad_GIB2_STONE));
	// New gib - slice
	bi::precache_model (Str (G->ad_GIB3_STONE));
	// New gib - small chunk/ball
	bi::precache_model (Str (G->ad_GIB4_STONE));
	// New gib - large chunk/ball
	bi::precache_model (Str (G->ad_GIB5_STONE));
}

// ad/ad_ai_gibs.qc:142
void ad_precache_poisongibs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_precache_poisongibs);
	G->ad_gibpoison = 1.0f;
	// New gib - arm/leg
	bi::precache_model (Str (G->ad_GIB1_POISON));
	// New gib - body
	bi::precache_model (Str (G->ad_GIB2_POISON));
	// New gib - slice
	bi::precache_model (Str (G->ad_GIB3_POISON));
	// New gib - small chunk/ball
	bi::precache_model (Str (G->ad_GIB4_POISON));
	// New gib - large chunk/ball
	bi::precache_model (Str (G->ad_GIB5_POISON));
}

// ad/ad_ai_gibs.qc:153
void ad_precache_bloodgibs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_precache_bloodgibs);
	G->ad_gibblood = 1.0f;
	// New gib - arm/leg
	bi::precache_model (Str (G->ad_GIB1_BLOOD));
	// New gib - body
	bi::precache_model (Str (G->ad_GIB2_BLOOD));
	// New gib - slice
	bi::precache_model (Str (G->ad_GIB3_BLOOD));
	// New gib - small chunk/ball
	bi::precache_model (Str (G->ad_GIB4_BLOOD));
	// New gib - large chunk/ball
	bi::precache_model (Str (G->ad_GIB5_BLOOD));
}

// ad/ad_ai_gibs.qc:164
float ad_check_gibsound (float ad_gibsound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_gibsound);
	if (ad_gibsound == qk::ad_GIB_IMPACT_HEAVY)
	{
		return 1.0f;
	}
	if (ad_gibsound == qk::ad_GIB_IMPACT_METALA)
	{
		return 1.0f;
	}
	if (ad_gibsound == qk::ad_GIB_IMPACT_METALB)
	{
		return 1.0f;
	}
	if (ad_gibsound == qk::ad_GIB_IMPACT_CHAIN)
	{
		return 1.0f;
	}
	if (ad_gibsound == qk::ad_GIB_IMPACT_WOOD)
	{
		return 1.0f;
	}
	if (ad_gibsound == qk::ad_GIB_IMPACT_ACID)
	{
		return 1.0f;
	}
	if (ad_gibsound == qk::ad_GIB_IMPACT_CUSTOM)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_gibs.qc:177
void ad_DPP_blood_trail (Ent ad_gibent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DPP_blood_trail);
	if ((float)((int)E (ad_gibent)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		bi::dprint (qstr::cannot_add_particle_trail_to_player);
		return;
	}
	if (E (ad_gibent)->ad_gibtype == qk::ad_GIBTYPE_STONE)
	{
		ad_gibent.set (&qfields::ad_traileffectnum, bi::particleeffectnum (Str (G->ad_DPP_TRSBLOOD)));
		return;
	}
	if (E (ad_gibent)->ad_gibtype == qk::ad_GIBTYPE_WOOD)
	{
		return;
	}
	if (E (ad_gibent)->ad_gibtype == qk::ad_GIBTYPE_GLASS)
	{
		return;
	}
	if (E (ad_gibent)->ad_gibtype == qk::ad_GIBTYPE_METAL)
	{
		return;
	}
	if (E (ad_gibent)->ad_gibtype == qk::ad_GIBTYPE_POISON)
	{
		ad_gibent.set (&qfields::ad_traileffectnum, bi::particleeffectnum (Str (G->ad_DPP_TRPBLOOD)));
		return;
	}
	ad_gibent.set (&qfields::ad_traileffectnum, bi::particleeffectnum (Str (G->ad_DPP_TRBLOOD)));
}

// ad/ad_ai_gibs.qc:212
glm::vec3 ad_DirectionForDamage (Ent self, float ad_gibforce)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DirectionForDamage);
	float ad_gftype, t0;
	glm::vec3 ad_gvel;
	if (self->ad_gibdir < 0.0f)
	{
		ad_gftype = self->ad_gibdir;
	}
	else
	{
		ad_gftype = self->max_health;
	}
	if (ad_gftype == qk::ad_MON_GIBFOUNTAIN)
	{
		ad_gvel.x = qc::ad_crandom () * 100.0f;
		ad_gvel.y = qc::ad_crandom () * 100.0f;
		ad_gvel.z = 100.0f + (100.0f * qbi::random ());
		return ad_gvel;
	}
	if (ad_gftype == qk::ad_MON_GIBEXPLOSION)
	{
		ad_gvel.x = qc::ad_crandom () * 250.0f;
		ad_gvel.y = qc::ad_crandom () * 250.0f;
		ad_gvel.z = 400.0f + (100.0f * qbi::random ());
		return ad_gvel;
	}
	if (ad_gftype == qk::ad_MON_XYGIBVELOCITY)
	{
		ad_gvel = bi::vectoangles (self->origin - E (self->enemy)->origin);
		bi::makevectors (ad_gvel);
		ad_gvel = G->v_forward * (50.0f + (100.0f * qbi::random ()));
		t0 = 200.0f * qc::ad_crandom ();
		ad_gvel = ad_gvel + (G->v_right * t0);
		ad_gvel.z = 100.0f + (100.0f * qbi::random ());
	}
	else if (ad_gftype == qk::ad_MON_NOGIBVELOCITY)
	{
		ad_gvel = bi::vectoangles (self->origin - E (self->enemy)->origin);
		bi::makevectors (ad_gvel);
		ad_gvel = G->v_forward * (50.0f + (100.0f * qbi::random ()));
		t0 = 100.0f * qc::ad_crandom ();
		ad_gvel = ad_gvel + (G->v_right * t0);
		ad_gvel.z = 30.0f;
	}
	else
	{
		if (ad_gftype == qk::ad_MON_GIBTARGET)
		{
			if (QI (QCPP_SNE (self->target, qstr::empty)))
			{
				qc::ad_TargetMovedir (self, self, 0.0f);
			}
			ad_gvel = self->movedir * (self->speed + (self->ad_gibvel.x * qbi::random ()));
			t0 = self->ad_gibvel.y;
			t0 = t0 * qc::ad_crandom ();
			ad_gvel = ad_gvel + (G->v_right * t0);
			t0 = self->ad_gibvel.z;
			t0 = t0 * qc::ad_crandom ();
			ad_gvel = ad_gvel + (G->v_up * t0);
			return ad_gvel;
		}
		if (gibblast::velocity (self, ad_gvel))
			return ad_gvel * 1.5f; // (gibblast: away from the blast, not from its enemy)
		ad_gvel = bi::vectoangles (self->origin - E (self->enemy)->origin);
		bi::makevectors (ad_gvel);
		ad_gvel = G->v_forward * (50.0f + (100.0f * qbi::random ()));
		t0 = 100.0f * qc::ad_crandom ();
		ad_gvel = ad_gvel + (G->v_right * t0);
		ad_gvel.z = 100.0f + (100.0f * qbi::random ());
	}
	if (ad_gibforce > -50.0f)
	{
		ad_gvel = ad_gvel * 1.25f;
	}
	return ad_gvel;
}

// ad/ad_ai_gibs.qc:279
void ad_RemoveGib (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RemoveGib);
	self.set (&qfields::waitmin, qk::ad_LARGE_TIMER);
	self.set (&qfields::think, game::Fn (fnum::ad_model_fade));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::ltime, self->nextthink);
}

// ad/ad_ai_gibs.qc:290
void ad_CheckFloorGib (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckFloorGib);
	if (self->ad_pain_finished > G->time)
	{
		if (self->ad_gibpartstyle > 0.0f)
		{
			if (qbi::random () < self->ad_gibpartchance)
			{
				glm::vec3 v0 = self->origin + self->ad_gibpartoffset;
				float t0 = self->ad_gibpartbase;
				t0 = t0 + (qbi::random () * self->ad_gibpartrnd);
				qc::ad_particle_explode (self, v0, t0, self->ad_gibpartlife + qbi::random (), self->ad_gibpartstyle, 0.0f);
			}
		}
		qc::ad_ent_floorcheck (self, qk::ad_FLOOR_TRACE_GIBS);
		if ((self->ad_gibAnimfinal > 0.0f) && (self->ad_gibAnimTimer < G->time))
		{
			if (self->ad_walkframe > self->ad_gibAnimfinal)
			{
				self.set (&qfields::ad_gibAnimfinal, 0.0f);
				qc::ad_RemoveGib (self);
				return;
			}
			self.set (&qfields::frame, self->ad_gibAnimstart + self->ad_walkframe);
			self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
		}
		self.set (&qfields::think, game::Fn (fnum::ad_CheckFloorGib));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	qc::ad_RemoveGib (self);
}

// ad/ad_ai_gibs.qc:325
void ad_TouchGib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TouchGib);
	// Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_gib1dmg > 0.0f && (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT))
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->ad_gib1dmg, qk::ad_DAMARMOR);
		game::self ().set (&qfields::ad_gib1dmg, 0.0f);
		qc::ad_SpawnExplosion (E (G->self)->ad_gib1exp, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// Touch function disabled
	if (E (G->self)->waitmin > G->time)
	{
		return;
	}
	// Ignore original monster
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// Ignore other temp entities
	if (E (G->other)->ad_classgroup == qk::ad_CG_TEMPENT)
	{
		return;
	}
	game::self ().set (&qfields::waitmin, (G->time + 2.0f) + (qbi::random () * 2.0f));
	if (E (G->self)->ad_pain_finished > (G->time + 0.100000001f))
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_CheckFloorGib));
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_FUNCMOVER)
	{
		if (E (G->self)->ad_waitmin2 > G->time)
		{
			return;
		}
		game::self ().set (&qfields::ad_waitmin2, qk::ad_LARGE_TIMER);
	}
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::volume, qk::ad_ATTN_GIB);
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
		if (E (G->self)->weapon > 0.0f)
		{
			game::self ().set (&qfields::volume, qk::ATTN_NORM);
			if (E (G->self)->weapon == qk::ad_GIB_IMPACT_HEAVY)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_HEAVY));
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_METALA)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_METALA));
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_METALB)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_METALB));
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_CHAIN)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_CHAIN));
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_WOOD)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_WOOD));
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_ACID)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_ACID));
			}
		}
		else if (E (G->self)->ad_gibtype == qk::ad_GIBTYPE_STONE)
		{
			game::self ().set (&qfields::lip, qbi::random () * 3.0f);
			if (E (G->self)->lip < 1.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT1_STONESOUND));
			}
			else if (E (G->self)->lip < 2.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT3_STONESOUND));
			}
			else
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT5_STONESOUND));
			}
		}
		else if (E (G->self)->ad_gibtype == qk::ad_GIBTYPE_METAL)
		{
			game::self ().set (&qfields::lip, qbi::random () * 3.0f);
			if (E (G->self)->lip < 1.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT1_METALSOUND));
			}
			else if (E (G->self)->lip < 2.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT3_METALSOUND));
			}
			else
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT5_METALSOUND));
			}
		}
		else if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
		{
			game::self ().set (&qfields::lip, qbi::random () * 5.0f);
			if (E (G->self)->lip < 1.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT1_SOUND));
			}
			else if (E (G->self)->lip < 2.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT2_SOUND));
			}
			else if (E (G->self)->lip < 3.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT3_SOUND));
			}
			else if (E (G->self)->lip < 4.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT4_SOUND));
			}
			else
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT5_SOUND));
			}
		}
	}
	if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), 1.0f, E (G->self)->volume);
	}
}

// ad/ad_ai_gibs.qc:418
void ad_ThrowGib (Ent self, float ad_gib_no, float ad_gib_qty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ThrowGib);
	float t0;
	while (frame.turn () && (ad_gib_qty > 0.0f))
	{
		G->ad_gibitem = Ent (bi::spawn ().ofs ());
		G->ad_gibitem.set (&qfields::owner, self);
		G->ad_gibitem.set (&qfields::classname, qstr::item_gib);
		G->ad_gibitem.set (&qfields::ad_classtype, qk::ad_CT_TEMPGIB);
		G->ad_gibitem.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
		G->ad_gibitem.set (&qfields::skin, 0.0f);
		G->ad_gibitem.set (&qfields::frame, 0.0f);
		if (self->ad_gib1dmg > 0.0f)
		{
			G->ad_gibitem.set (&qfields::ad_gib1dmg, self->ad_gib1dmg);
		}
		if (self->ad_gib1exp > 0.0f)
		{
			G->ad_gibitem.set (&qfields::ad_gib1exp, self->ad_gib1exp);
		}
		if (self->ad_gibtype != 0.0f)
		{
			G->ad_gibitem.set (&qfields::ad_gibtype, self->ad_gibtype);
		}
		if (G->ad_ext_dppart != 0.0f)
		{
			qc::ad_DPP_blood_trail (G->ad_gibitem);
		}
		switch (qcpp_case (ad_gib_no))
		{
			case 1:
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB1_STONE));
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB1_POISON));
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB1_BLOOD));
				}
				break;
			case 2:
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB2_STONE));
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB2_POISON));
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB2_BLOOD));
				}
				break;
			case 3:
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB3_STONE));
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB3_POISON));
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB3_BLOOD));
				}
				break;
			case 4:
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB4_STONE));
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB4_POISON));
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB4_BLOOD));
				}
				break;
			case 5:
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB5_STONE));
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB5_POISON));
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB5_BLOOD));
				}
				break;
			case 11:
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib1mdl);
				if (self->ad_gib1sound == qk::ad_GIB_IMPACT_CUSTOM)
				{
					G->ad_gibitem.set (&qfields::noise, self->ad_gib1soundx);
				}
				else
				{
					G->ad_gibitem.set (&qfields::weapon, self->ad_gib1sound);
				}
				if (self->ad_gib1skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib1skin);
				}
				if (self->ad_gib1frame > 0.0f)
				{
					G->ad_gibitem.set (&qfields::frame, qbi::rint (qbi::random () * self->ad_gib1frame));
				}
				if (!QI (qc::ad_CheckZeroVector (self->ad_gib1origin)))
				{
					G->ad_gibitem.set (&qfields::oldorigin, self->ad_gib1origin);
				}
				break;
			case 12:
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib2mdl);
				if (self->ad_gib2sound == qk::ad_GIB_IMPACT_CUSTOM)
				{
					G->ad_gibitem.set (&qfields::noise, self->ad_gib2soundx);
				}
				else
				{
					G->ad_gibitem.set (&qfields::weapon, self->ad_gib2sound);
				}
				if (self->ad_gib2skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib2skin);
				}
				if (self->ad_gib2frame > 0.0f)
				{
					G->ad_gibitem.set (&qfields::frame, qbi::rint (qbi::random () * self->ad_gib2frame));
				}
				if (!QI (qc::ad_CheckZeroVector (self->ad_gib2origin)))
				{
					G->ad_gibitem.set (&qfields::oldorigin, self->ad_gib2origin);
				}
				break;
			case 13:
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib3mdl);
				if (self->ad_gib3sound == qk::ad_GIB_IMPACT_CUSTOM)
				{
					G->ad_gibitem.set (&qfields::noise, self->ad_gib3soundx);
				}
				else
				{
					G->ad_gibitem.set (&qfields::weapon, self->ad_gib3sound);
				}
				if (self->ad_gib3skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib3skin);
				}
				if (self->ad_gib3frame > 0.0f)
				{
					G->ad_gibitem.set (&qfields::frame, qbi::rint (qbi::random () * self->ad_gib3frame));
				}
				if (!QI (qc::ad_CheckZeroVector (self->ad_gib3origin)))
				{
					G->ad_gibitem.set (&qfields::oldorigin, self->ad_gib3origin);
				}
				break;
			case 14:
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib4mdl);
				if (self->ad_gib4skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib4skin);
				}
				break;
			case 15:
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib5mdl);
				if (self->ad_gib5skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib5skin);
				}
				break;
			case 25:
				G->ad_gibitem.set (&qfields::mdl, self->ad_headmdl);
				G->ad_gibitem.set (&qfields::skin, self->skin);
				break;
		}
		if (self->ad_gibpartstyle > 0.0f)
		{
			if (self->ad_gibpartbase > 0.0f)
			{
				G->ad_gibitem.set (&qfields::ad_gibpartbase, self->ad_gibpartbase);
			}
			else
			{
				G->ad_gibitem.set (&qfields::ad_gibpartbase, 1.0f);
			}
			if (self->ad_gibpartrnd > 0.0f)
			{
				G->ad_gibitem.set (&qfields::ad_gibpartrnd, self->ad_gibpartrnd);
			}
			else
			{
				G->ad_gibitem.set (&qfields::ad_gibpartrnd, 1.0f);
			}
			if (self->ad_gibpartlife > 0.0f)
			{
				G->ad_gibitem.set (&qfields::ad_gibpartlife, self->ad_gibpartlife);
			}
			else
			{
				G->ad_gibitem.set (&qfields::ad_gibpartlife, 0.5f);
			}
			if (self->ad_gibpartchance > 0.0f)
			{
				G->ad_gibitem.set (&qfields::ad_gibpartchance, self->ad_gibpartchance);
			}
			else
			{
				G->ad_gibitem.set (&qfields::ad_gibpartchance, 0.5f);
			}
			G->ad_gibitem.set (&qfields::ad_gibpartoffset, self->ad_gibpartoffset);
			G->ad_gibitem.set (&qfields::ad_gibpartstyle, self->ad_gibpartstyle);
		}
		if (self->ad_gibAnimfinal > 0.0f)
		{
			G->ad_gibitem.set (&qfields::ad_walkframe, 0.0f);
			G->ad_gibitem.set (&qfields::ad_gibAnimstart, self->ad_gibAnimstart);
			G->ad_gibitem.set (&qfields::ad_gibAnimfinal, self->ad_gibAnimfinal);
			G->ad_gibitem.set (&qfields::ad_gibAnimTimer,
			                   (G->time + self->ad_gibAnimTimer) + (qbi::random () * (self->ad_gibAnimTimer * 2.0f)));
		}
		G->ad_gibitem.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		G->ad_gibitem.set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setmodel (G->ad_gibitem, E (G->ad_gibitem)->mdl);
		if (!QI (qc::ad_CheckZeroVector (self->ad_gibmins)))
		{
			bi::setsize (G->ad_gibitem, self->ad_gibmins, self->ad_gibmaxs);
		}
		else
		{
			bi::setsize (G->ad_gibitem, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		}
		if (ad_gib_no < 10.0f)
		{
			G->ad_gibitem.set (&qfields::frame, qbi::rint (qbi::random () * 9.0f));
		}
		if (ad_gib_no == 25.0f)
		{
			G->ad_gibitem.set (&qfields::oldorigin, self->origin);
			bi::setorigin (G->ad_gibitem, E (G->ad_gibitem)->oldorigin);
			t0 = 50.0f * qc::ad_crandom ();
			QSETF (G->ad_gibitem, fld::velocity_x, 466333, t0);
			t0 = 50.0f * qc::ad_crandom ();
			QSETF (G->ad_gibitem, fld::velocity_y, 466337, t0);
			QSETF (G->ad_gibitem, fld::velocity_z, 466342, 200.0f + (100.0f * qbi::random ()));
			G->ad_gibitem.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETF (G->ad_gibitem, fld::avelocity_y, 466349, 200.0f + (qbi::random () * 200.0f));
			t0 = qbi::random () * 360.0f;
			G->ad_gibitem.set (&qfields::ideal_yaw, t0);
			QSETF (G->ad_gibitem, fld::angles_y, 466355, t0);
		}
		else
		{
			if (self->ad_classtype == qk::ad_CT_MISCGIBF)
			{
				G->ad_gibitem.set (&qfields::oldorigin, self->origin);
			}
			if (qc::ad_CheckZeroVector (E (G->ad_gibitem)->oldorigin) != 0.0f)
			{
				float t98 = qc::ad_crandom ();
				QSETF (G->ad_gibitem, fld::oldorigin, 466372, t98 * (self->ad_bbmaxs.x * 0.75f));
				F (OFS_RETURN) = qc::ad_crandom ();
				QSETF (G->ad_gibitem, fld::oldorigin_y, 466378, F (OFS_RETURN) * (self->ad_bbmaxs.y * 0.75f));
				if ((self->ad_bbmaxs.z == 0.0f) && (self->ad_bbmins.z == 0.0f))
				{
					QSETF (G->ad_gibitem, fld::oldorigin_z, 466387, 0.0f);
				}
				if (self->ad_bbmaxs.z < 8.0f)
				{
					QSETF (G->ad_gibitem,
					       fld::oldorigin_z,
					       466399,
					       0.0f - (((self->ad_bbmaxs.z - self->ad_bbmins.z) * 0.5f) * qbi::random ()));
				}
				else
				{
					QSETF (G->ad_gibitem, fld::oldorigin_z, 466406, (qbi::random () * self->ad_bbmaxs.z) + -12.0f);
				}
				G->ad_gibitem.set (&qfields::oldorigin, (E (G->ad_gibitem)->oldorigin + self->origin) + self->ad_gib_ofs);
			}
			bi::setorigin (G->ad_gibitem, E (G->ad_gibitem)->oldorigin);
			QSETV (OFS_RETURN, qc::ad_DirectionForDamage (self, self->health));
			QSETV3 (G->ad_gibitem, fld::velocity_x, 466420, QV (OFS_RETURN));
			t0 = qbi::random () * 360.0f;
			G->ad_gibitem.set (&qfields::ideal_yaw, t0);
			QSETF (G->ad_gibitem, fld::angles_y, 466426, t0);
			if (ad_gib_no < 10.0f)
			{
				QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
				QSETV3 (G->ad_gibitem, fld::avelocity, 466434, QV (OFS_RETURN));
			}
			else
			{
				glm::vec3 v0 = qc::ad_crandom () * glm::vec3 (0.0f, 300.0f, 0.0f);
				G->ad_gibitem.set (&qfields::avelocity, v0);
			}
		}
		if (bi::pointcontents (E (G->ad_gibitem)->oldorigin) == qk::CONTENT_WATER)
		{
			G->ad_gibitem.set (&qfields::gravity, 0.349999994f);
			QSETF (G->ad_gibitem, fld::velocity_z, 466447, 0.0f);
		}
		G->ad_gibitem.set (&qfields::touch, game::Fn (fnum::ad_TouchGib));
		G->ad_gibitem.set (&qfields::nextthink, (G->time + qk::ad_GIB_FADETIME) + (qbi::random () * qk::ad_GIB_FADETIME));
		G->ad_gibitem.set (&qfields::ad_pain_finished, E (G->ad_gibitem)->nextthink);
		G->ad_gibitem.set (&qfields::think, game::Fn (fnum::ad_RemoveGib));
		qc::VR_AD_GibThrown (self, G->ad_gibitem, ad_gib_no);
		ad_gib_qty = ad_gib_qty - 1.0f;
	}
}

// ad/ad_ai_gibs.qc:628
void ad_monster_ThrowGib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ThrowGib);
	// Monster has offical gone to pieces ;)
	game::self ().set (&qfields::ad_gibbed, 1.0f);
	qc::VR_AD_Gibbed (game::self ());
	if (E (G->self)->ad_classgroup == qk::ad_CG_ZOMBIE)
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::zombie_z_gib_wav, 1.0f, qk::ATTN_NORM);
	}
	else if (E (G->self)->ad_gibtype == qk::ad_GIBTYPE_STONE)
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB_SOUND_SDEATH), 1.0f, qk::ATTN_NORM);
	}
	else
	{
		game::self ().set (&qfields::lip, qbi::random () * 4.0f);
		if (E (G->self)->lip < 1.0f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB1_SOUND), 1.0f, qk::ATTN_NORM);
		}
		else if (E (G->self)->lip < 2.0f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB3_SOUND), 1.0f, qk::ATTN_NORM);
		}
		else if (E (G->self)->ad_blockudeath != 0.0f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB5_SOUND), 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB_SOUND_UDEATH), 1.0f, qk::ATTN_NORM);
		}
	}
	if (E (G->self)->ad_th_gibdie)
	{
		QCALLD (E (G->self)->ad_th_gibdie);
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->ad_gib1mdl, qstr::empty)))
	{
		qc::ad_ThrowGib (game::self (), 11.0f, 1.0f);
	}
	if (QI (QCPP_SNE (E (G->self)->ad_gib2mdl, qstr::empty)))
	{
		qc::ad_ThrowGib (game::self (), 12.0f, 1.0f);
	}
	if (QI (QCPP_SNE (E (G->self)->ad_gib3mdl, qstr::empty)))
	{
		qc::ad_ThrowGib (game::self (), 13.0f, 1.0f);
	}
	if (QI (QCPP_SNE (E (G->self)->ad_gib4mdl, qstr::empty)))
	{
		qc::ad_ThrowGib (game::self (), 14.0f, 1.0f);
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONDEMON)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 1.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 3.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONDROLE)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 4.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONDOG)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 1.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 1.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONWRAITH)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 3.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONSHAL)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONGOLEM)
	{
		qc::ad_ThrowGib (game::self (), 11.0f, 4.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 12.0f, 8.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONSCORPION)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_SPIDER)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 11.0f, qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONELF)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 3.0f + qbi::rint (qbi::random () * 3.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONSANTA)
	{
		qc::ad_ThrowGib (game::self (), 3.0f, 1.0f);
		qc::ad_ThrowGib (game::self (), 4.0f, 8.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 4.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 13.0f, 8.0f + qbi::rint (qbi::random () * 4.0f));
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_FISH)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 3.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 1.0f);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONBOIL)
	{
		qc::ad_ThrowGib (game::self (), 3.0f, 1.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, 4.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, 5.0f + qbi::rint (qbi::random () * 3.0f));
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_ZOMBIE)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 3.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 1.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_OGRE)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 1.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_DCAPTAIN)
	{
		qc::ad_ThrowGib (game::self (), 3.0f, 1.0f);
		qc::ad_ThrowGib (game::self (), 4.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONGARGOYLE)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 2.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 1.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONGAUNT)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 3.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONWIZARD)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 3.0f + qbi::rint (qbi::random () * 3.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONSHAM)
	{
		qc::ad_ThrowGib (game::self (), 3.0f, 1.0f);
		qc::ad_ThrowGib (game::self (), 4.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONBOGLORD)
	{
		qc::ad_ThrowGib (game::self (), 4.0f, 5.0f + qbi::rint (qbi::random () * 5.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 10.0f + qbi::rint (qbi::random () * 10.0f));
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONMINOTAUR)
	{
		qc::ad_ThrowGib (game::self (), 3.0f, 1.0f);
		qc::ad_ThrowGib (game::self (), 4.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
	}
	else
	{
		if (E (G->self)->ad_blockudeath != 0.0f)
		{
			qc::ad_ThrowGib (game::self (), 3.0f, qbi::rint (qbi::random () * 2.0f));
		}
		else
		{
			if (qbi::random () < 0.5f)
			{
				qc::ad_ThrowGib (game::self (), 2.0f, 1.0f);
			}
		}
		qc::ad_ThrowGib (game::self (), 4.0f, 3.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, 1.0f + qbi::rint (qbi::random ()));
	}
	if (QI (QCPP_SNE (E (G->self)->ad_headmdl, qstr::empty)))
	{
		if (E (G->self)->max_health == qk::ad_MON_NOGIBVELOCITY)
		{
			qc::ad_ThrowGib (game::self (), 4.0f, qbi::rint (qbi::random () * 4.0f));
		}
		else
		{
			qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
		}
	}
	qc::ad_entity_hide (G->self);
}

// ad/ad_ai_gibs.qc:794
void ad_monster_check_gib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_check_gib);
	if (E (G->self)->ad_gibhealth == qk::ad_MON_NEVERGIB)
	{
		return;
	}
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	if (E (G->self)->ad_gibbed != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_gibondeath != 0.0f)
	{
		game::self ().set (&qfields::health, E (G->self)->ad_gibhealth);
	}
	if ((E (G->self)->health < (E (G->self)->ad_gibhealth + 1.0f)) || E (G->self)->ad_gibondeath)
	{
		qc::ad_monster_ThrowGib ();
		qc::ad_monster_gibrandomizer ();
	}
}

// ad/ad_ai_gibs.qc:821
void ad_monster_flrbody_gib (Ent ad_onflr, float ad_impactdmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_flrbody_gib);
	// no more body gibbing
	ad_onflr.set (&qfields::ad_bodyonflr, G->ad_string_null);
	// save self/other
	int ad_tself = G->self.ofs ();
	int ad_tother = G->other.ofs ();
	// switch around
	G->self = ad_onflr;
	G->other = Ent (ad_tself);
	if (E (ad_onflr)->ad_classgroup == qk::ad_CG_ZOMBIE)
	{
		game::self ().set (&qfields::health, 0.0f);
		qc::ad_Killed (ad_onflr, Ent (ad_tself));
		// use minimal velocity
	}
	else
	{
		game::self ().set (&qfields::max_health, qk::ad_MON_NOGIBVELOCITY);
		// throw parts
		qc::ad_monster_ThrowGib ();
		// switch back
	}
	G->self = Ent (ad_tself);
	G->other = Ent (ad_tother);
	qc::ad_SpawnBlood (ad_onflr, E (ad_onflr)->origin, glm::vec3 (0.0f, 0.0f, 50.0f), ad_impactdmg * 4.0f);
	if (E (ad_onflr)->ad_bodyonflrtrig.id ())
	{
		qc::ad_trigger_strs (E (ad_onflr)->ad_bodyonflrtrig, G->self);
	}
	qc::ad_entity_hide (ad_onflr);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
