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
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	// ad_gibstone = ad_TRUE;
	G->ad_gibstone = 1.0f;
	// precache_model (ad_GIB1_STONE);   // New gib - arm/leg
	bi::precache_model (Str (G->ad_GIB1_STONE));
	// precache_model (ad_GIB2_STONE);   // New gib - body
	bi::precache_model (Str (G->ad_GIB2_STONE));
	// precache_model (ad_GIB3_STONE);   // New gib - slice
	bi::precache_model (Str (G->ad_GIB3_STONE));
	// precache_model (ad_GIB4_STONE);   // New gib - small chunk/ball
	bi::precache_model (Str (G->ad_GIB4_STONE));
	// precache_model (ad_GIB5_STONE);   // New gib - large chunk/ball
	bi::precache_model (Str (G->ad_GIB5_STONE));
	// };
}

// ad/ad_ai_gibs.qc:142
void ad_precache_poisongibs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_precache_poisongibs);
	// ad_gibpoison = ad_TRUE;
	G->ad_gibpoison = 1.0f;
	// precache_model (ad_GIB1_POISON);   // New gib - arm/leg
	bi::precache_model (Str (G->ad_GIB1_POISON));
	// precache_model (ad_GIB2_POISON);   // New gib - body
	bi::precache_model (Str (G->ad_GIB2_POISON));
	// precache_model (ad_GIB3_POISON);   // New gib - slice
	bi::precache_model (Str (G->ad_GIB3_POISON));
	// precache_model (ad_GIB4_POISON);   // New gib - small chunk/ball
	bi::precache_model (Str (G->ad_GIB4_POISON));
	// precache_model (ad_GIB5_POISON);   // New gib - large chunk/ball
	bi::precache_model (Str (G->ad_GIB5_POISON));
	// };
}

// ad/ad_ai_gibs.qc:153
void ad_precache_bloodgibs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_precache_bloodgibs);
	// ad_gibblood = ad_TRUE;
	G->ad_gibblood = 1.0f;
	// precache_model (ad_GIB1_BLOOD);   // New gib - arm/leg
	bi::precache_model (Str (G->ad_GIB1_BLOOD));
	// precache_model (ad_GIB2_BLOOD);   // New gib - body
	bi::precache_model (Str (G->ad_GIB2_BLOOD));
	// precache_model (ad_GIB3_BLOOD);   // New gib - slice
	bi::precache_model (Str (G->ad_GIB3_BLOOD));
	// precache_model (ad_GIB4_BLOOD);   // New gib - small chunk/ball
	bi::precache_model (Str (G->ad_GIB4_BLOOD));
	// precache_model (ad_GIB5_BLOOD);   // New gib - large chunk/ball
	bi::precache_model (Str (G->ad_GIB5_BLOOD));
	// };
}

// ad/ad_ai_gibs.qc:164
float ad_check_gibsound (float ad_gibsound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_gibsound);
	// if (ad_gibsound == ad_GIB_IMPACT_HEAVY) return ad_TRUE;
	if (ad_gibsound == qk::ad_GIB_IMPACT_HEAVY)
	{
		return 1.0f;
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_METALA) return ad_TRUE;
	if (ad_gibsound == qk::ad_GIB_IMPACT_METALA)
	{
		return 1.0f;
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_METALB) return ad_TRUE;
	if (ad_gibsound == qk::ad_GIB_IMPACT_METALB)
	{
		return 1.0f;
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_CHAIN) return ad_TRUE;
	if (ad_gibsound == qk::ad_GIB_IMPACT_CHAIN)
	{
		return 1.0f;
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_WOOD) return ad_TRUE;
	if (ad_gibsound == qk::ad_GIB_IMPACT_WOOD)
	{
		return 1.0f;
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_ACID) return ad_TRUE;
	if (ad_gibsound == qk::ad_GIB_IMPACT_ACID)
	{
		return 1.0f;
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_CUSTOM) return ad_TRUE;
	if (ad_gibsound == qk::ad_GIB_IMPACT_CUSTOM)
	{
		return 1.0f;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_gibs.qc:177
void ad_DPP_blood_trail (Ent ad_gibent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DPP_blood_trail);
	// if (ad_gibent.flags & ad_FL_CLIENT) {
	if ((float)((int)E (ad_gibent)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// dprint("\b[GIB]\b Cannot add particle trail to player!\n");
		bi::dprint (qstr::cannot_add_particle_trail_to_player);
		// return;
		return;
	}
	// if (ad_gibent.ad_gibtype == ad_GIBTYPE_STONE) {
	if (E (ad_gibent)->ad_gibtype == qk::ad_GIBTYPE_STONE)
	{
		// ad_gibent.ad_traileffectnum = particleeffectnum(ad_DPP_TRSBLOOD);
		ad_gibent.set (&qfields::ad_traileffectnum, bi::particleeffectnum (Str (G->ad_DPP_TRSBLOOD)));
		// };
		return;
	}
	// else if (ad_gibent.ad_gibtype == ad_GIBTYPE_WOOD) {}
	if (E (ad_gibent)->ad_gibtype == qk::ad_GIBTYPE_WOOD)
	{
		// };
		return;
	}
	// else if (ad_gibent.ad_gibtype == ad_GIBTYPE_GLASS) {}
	if (E (ad_gibent)->ad_gibtype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// };
		return;
	}
	// else if (ad_gibent.ad_gibtype == ad_GIBTYPE_METAL) {}
	if (E (ad_gibent)->ad_gibtype == qk::ad_GIBTYPE_METAL)
	{
		// };
		return;
	}
	// else if (ad_gibent.ad_gibtype == ad_GIBTYPE_POISON) {
	if (E (ad_gibent)->ad_gibtype == qk::ad_GIBTYPE_POISON)
	{
		// ad_gibent.ad_traileffectnum = particleeffectnum(ad_DPP_TRPBLOOD);
		ad_gibent.set (&qfields::ad_traileffectnum, bi::particleeffectnum (Str (G->ad_DPP_TRPBLOOD)));
		// };
		return;
	}
	// ad_gibent.ad_traileffectnum = particleeffectnum(ad_DPP_TRBLOOD);
	ad_gibent.set (&qfields::ad_traileffectnum, bi::particleeffectnum (Str (G->ad_DPP_TRBLOOD)));
	// };
}

// ad/ad_ai_gibs.qc:212
glm::vec3 ad_DirectionForDamage (Ent self, float ad_gibforce)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DirectionForDamage);
	float ad_gftype, t0, t4;
	glm::vec3 ad_gvel, v0;
	// if (self.ad_gibdir < 0) ad_gftype = self.ad_gibdir;
	if (self->ad_gibdir < 0.0f)
	{
		ad_gftype = self->ad_gibdir;
		// else ad_gftype = self.max_health;
	}
	else
	{
		ad_gftype = self->max_health;
		// if (ad_gftype == ad_MON_GIBFOUNTAIN) {
	}
	if (ad_gftype == qk::ad_MON_GIBFOUNTAIN)
	{
		// ad_gvel_x = ad_crandom()*100;
		ad_gvel.x = qc::ad_crandom () * 100.0f;
		// ad_gvel_y = ad_crandom()*100;
		ad_gvel.y = qc::ad_crandom () * 100.0f;
		// ad_gvel_z = 100 + (100 * random());
		t0 = 100.0f * qbi::random ();
		ad_gvel.z = 100.0f + t0;
		// return ad_gvel;
		return ad_gvel;
	}
	// else if (ad_gftype == ad_MON_GIBEXPLOSION) {
	if (ad_gftype == qk::ad_MON_GIBEXPLOSION)
	{
		// ad_gvel_x = ad_crandom()*250;
		ad_gvel.x = qc::ad_crandom () * 250.0f;
		// ad_gvel_y = ad_crandom()*250;
		ad_gvel.y = qc::ad_crandom () * 250.0f;
		// ad_gvel_z = 400 + (100 * random());
		t0 = 100.0f * qbi::random ();
		ad_gvel.z = 400.0f + t0;
		// return ad_gvel;
		return ad_gvel;
	}
	// else if (ad_gftype == ad_MON_XYGIBVELOCITY) {
	if (ad_gftype == qk::ad_MON_XYGIBVELOCITY)
	{
		// ad_gvel = vectoangles(self.origin - self.enemy.origin);
		ad_gvel = bi::vectoangles (self->origin - E (self->enemy)->origin);
		// makevectors(ad_gvel);
		bi::makevectors (ad_gvel);
		// ad_gvel = v_forward * (50 + (100 * random()));
		t0 = 100.0f * qbi::random ();
		ad_gvel = G->v_forward * (50.0f + t0);
		// ad_gvel = ad_gvel + (v_right * (200 * ad_crandom()));
		t0 = 200.0f * qc::ad_crandom ();
		ad_gvel = ad_gvel + (G->v_right * t0);
		// ad_gvel_z = 100 + (100 * random());
		t0 = 100.0f * qbi::random ();
		ad_gvel.z = 100.0f + t0;
		// else if (ad_gftype == ad_MON_NOGIBVELOCITY) {
	}
	else if (ad_gftype == qk::ad_MON_NOGIBVELOCITY)
	{
		// ad_gvel = vectoangles(self.origin - self.enemy.origin);
		ad_gvel = bi::vectoangles (self->origin - E (self->enemy)->origin);
		// makevectors(ad_gvel);
		bi::makevectors (ad_gvel);
		// ad_gvel = v_forward * (50 + (100 * random()));
		t0 = 100.0f * qbi::random ();
		ad_gvel = G->v_forward * (50.0f + t0);
		// ad_gvel = ad_gvel + (v_right * (100 * ad_crandom()));
		t0 = 100.0f * qc::ad_crandom ();
		ad_gvel = ad_gvel + (G->v_right * t0);
		// ad_gvel_z = 30;
		ad_gvel.z = 30.0f;
		// else if (ad_gftype == ad_MON_GIBTARGET) {
	}
	else
	{
		if (ad_gftype == qk::ad_MON_GIBTARGET)
		{
			// if (self.target != "") ad_TargetMovedir(self, ad_FALSE);
			if (QI (QCPP_SNE (self->target, qstr::empty)))
			{
				qc::ad_TargetMovedir (self, self, 0.0f);
			}
			// ad_gvel = self.movedir * (self.speed + (self.ad_gibvel_x * random()));
			v0 = self->movedir;
			t0 = self->speed;
			t4 = self->ad_gibvel.x;
			t4 = t4 * qbi::random ();
			ad_gvel = v0 * (t0 + t4);
			// ad_gvel = ad_gvel + (v_right * (self.ad_gibvel_y * ad_crandom()));
			t0 = self->ad_gibvel.y;
			t0 = t0 * qc::ad_crandom ();
			ad_gvel = ad_gvel + (G->v_right * t0);
			// ad_gvel = ad_gvel + (v_up * (self.ad_gibvel_z * ad_crandom()));
			t0 = self->ad_gibvel.z;
			t0 = t0 * qc::ad_crandom ();
			ad_gvel = ad_gvel + (G->v_up * t0);
			// return ad_gvel;
			return ad_gvel;
		}
		if (gibblast::velocity (self, ad_gvel))
			return ad_gvel * 1.5f; // (gibblast: away from the blast, not from its enemy)
		// ad_gvel = vectoangles(self.origin - self.enemy.origin);
		ad_gvel = bi::vectoangles (self->origin - E (self->enemy)->origin);
		// makevectors(ad_gvel);
		bi::makevectors (ad_gvel);
		// ad_gvel = v_forward * (50 + (100 * random()));
		t0 = 100.0f * qbi::random ();
		ad_gvel = G->v_forward * (50.0f + t0);
		// ad_gvel = ad_gvel + (v_right * (100 * ad_crandom()));
		t0 = 100.0f * qc::ad_crandom ();
		ad_gvel = ad_gvel + (G->v_right * t0);
		// ad_gvel_z = 100 + (100 * random());
		t0 = 100.0f * qbi::random ();
		ad_gvel.z = 100.0f + t0;
		// if (ad_gibforce > -50) ad_gvel = ad_gvel * 1.25;
	}
	if (ad_gibforce > -50.0f)
	{
		ad_gvel = ad_gvel * 1.25f;
	}
	// return ad_gvel;
	return ad_gvel;
}

// ad/ad_ai_gibs.qc:279
void ad_RemoveGib (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RemoveGib);
	// self.waitmin = ad_LARGE_TIMER;
	self.set (&qfields::waitmin, qk::ad_LARGE_TIMER);
	// self.think = ad_model_fade;
	self.set (&qfields::think, G->ad_model_fade);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ltime = self.nextthink;
	self.set (&qfields::ltime, self->nextthink);
	// };
}

// ad/ad_ai_gibs.qc:290
void ad_CheckFloorGib (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckFloorGib);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (self.ad_pain_finished > time) {
	if (self->ad_pain_finished > G->time)
	{
		// if (self.ad_gibpartstyle > 0) {
		if (self->ad_gibpartstyle > 0.0f)
		{
			// if (random() < self.ad_gibpartchance) {
			F (OFS_RETURN) = qbi::random ();
			if (F (OFS_RETURN) < self->ad_gibpartchance)
			{
				// ad_particle_explode(self.origin+self.ad_gibpartoffset, self.ad_gibpartbase+random()*self.ad_gibpartrnd, self.ad_gibpartlife+random(), self.ad_gibpartstyle, 0);
				v0 = self->origin + self->ad_gibpartoffset;
				t0 = self->ad_gibpartbase;
				F (OFS_RETURN) = qbi::random ();
				t0 = t0 + (F (OFS_RETURN) * self->ad_gibpartrnd);
				t1 = self->ad_gibpartlife;
				t1 = t1 + qbi::random ();
				qc::ad_particle_explode (self, v0, t0, t1, self->ad_gibpartstyle, 0.0f);
			}
			// ad_ent_floorcheck(self, ad_FLOOR_TRACE_GIBS);
		}
		qc::ad_ent_floorcheck (self, qk::ad_FLOOR_TRACE_GIBS);
		// if (self.ad_gibAnimfinal > 0 && self.ad_gibAnimTimer < time) {
		t0 = self->ad_gibAnimfinal > 0.0f;
		if (QI (t0))
		{
			t1 = self->ad_gibAnimTimer < G->time;
		}
		if (t0 && t1)
		{
			// if (self.ad_walkframe > self.ad_gibAnimfinal) {
			if (self->ad_walkframe > self->ad_gibAnimfinal)
			{
				// self.ad_gibAnimfinal = 0;
				self.set (&qfields::ad_gibAnimfinal, 0.0f);
				// ad_RemoveGib();
				qc::ad_RemoveGib (self);
				// return;
				return;
			}
			// self.frame = self.ad_gibAnimstart + self.ad_walkframe;
			t0 = self->ad_gibAnimstart + self->ad_walkframe;
			self.set (&qfields::frame, t0);
			// self.ad_walkframe = self.ad_walkframe + 1;
			self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
		}
		// self.think = ad_CheckFloorGib;
		self.set (&qfields::think, G->ad_CheckFloorGib);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// };
		return;
	}
	// else ad_RemoveGib();
	qc::ad_RemoveGib (self);
	// };
}

// ad/ad_ai_gibs.qc:325
void ad_TouchGib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TouchGib);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// if (self.ad_gib1dmg > 0 && other.flags & ad_FL_CLIENT) {
	if (E (G->self)->ad_gib1dmg > 0.0f && (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT))
	{
		// ad_T_Damage (other, self, self, self.ad_gib1dmg, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->ad_gib1dmg, qk::ad_DAMARMOR);
		// self.ad_gib1dmg = 0;
		game::self ().set (&qfields::ad_gib1dmg, 0.0f);
		// ad_SpawnExplosion(self.ad_gib1exp, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion (E (G->self)->ad_gib1exp, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
		// ad_entity_remove(self, 0.1);
		qc::ad_entity_remove (G->self, 0.100000001f);
		// return;
		return;
	}
	// if (self.waitmin > time) return;   // Touch function disabled
	if (E (G->self)->waitmin > G->time)
	{
		return;
	}
	// if (other == self.owner) return;   // Ignore original monster
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (other.ad_classgroup == ad_CG_TEMPENT) return; // Ignore other temp entities
	if (E (G->other)->ad_classgroup == qk::ad_CG_TEMPENT)
	{
		return;
	}
	// self.waitmin = time + 2 + random() * 2;
	t0 = G->time + 2.0f;
	t1 = qbi::random () * 2.0f;
	t0 = t0 + t1;
	game::self ().set (&qfields::waitmin, t0);
	// if (self.ad_pain_finished > time + 0.1) {
	if (E (G->self)->ad_pain_finished > (G->time + 0.100000001f))
	{
		// self.think = ad_CheckFloorGib;
		game::self ().set (&qfields::think, G->ad_CheckFloorGib);
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (other.ad_classgroup == ad_CG_FUNCMOVER) {
	if (E (G->other)->ad_classgroup == qk::ad_CG_FUNCMOVER)
	{
		// if (self.ad_waitmin2 > time) return;
		if (E (G->self)->ad_waitmin2 > G->time)
		{
			return;
		}
		// self.ad_waitmin2 = ad_LARGE_TIMER;
		game::self ().set (&qfields::ad_waitmin2, qk::ad_LARGE_TIMER);
	}
	// if (self.noise == "") {
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		// self.volume = ad_ATTN_GIB;
		game::self ().set (&qfields::volume, qk::ad_ATTN_GIB);
		// self.noise = ad_SOUND_EMPTY;
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
		// if (self.weapon > 0) {
		if (E (G->self)->weapon > 0.0f)
		{
			// self.volume = ad_ATTN_NORM;
			game::self ().set (&qfields::volume, qk::ATTN_NORM);
			// if (self.weapon == ad_GIB_IMPACT_HEAVY) self.noise = ad_GIB_SOUND_HEAVY;
			if (E (G->self)->weapon == qk::ad_GIB_IMPACT_HEAVY)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_HEAVY));
				// else if (self.weapon == ad_GIB_IMPACT_METALA) self.noise = ad_GIB_SOUND_METALA;
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_METALA)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_METALA));
				// else if (self.weapon == ad_GIB_IMPACT_METALB) self.noise = ad_GIB_SOUND_METALB;
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_METALB)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_METALB));
				// else if (self.weapon == ad_GIB_IMPACT_CHAIN) self.noise = ad_GIB_SOUND_CHAIN;
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_CHAIN)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_CHAIN));
				// else if (self.weapon == ad_GIB_IMPACT_WOOD) self.noise = ad_GIB_SOUND_WOOD;
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_WOOD)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_WOOD));
				// else if (self.weapon == ad_GIB_IMPACT_ACID) self.noise = ad_GIB_SOUND_ACID;
			}
			else if (E (G->self)->weapon == qk::ad_GIB_IMPACT_ACID)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIB_SOUND_ACID));
			}
			// else {
			// if (self.ad_gibtype == ad_GIBTYPE_STONE) {
		}
		else if (E (G->self)->ad_gibtype == qk::ad_GIBTYPE_STONE)
		{
			// self.lip = random() * 3;
			t0 = qbi::random () * 3.0f;
			game::self ().set (&qfields::lip, t0);
			// if (self.lip < 1) self.noise = ad_GIBHIT1_STONESOUND;
			if (E (G->self)->lip < 1.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT1_STONESOUND));
				// else if (self.lip < 2) self.noise = ad_GIBHIT3_STONESOUND;
			}
			else if (E (G->self)->lip < 2.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT3_STONESOUND));
				// else self.noise = ad_GIBHIT5_STONESOUND;
			}
			else
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT5_STONESOUND));
				// else if (self.ad_gibtype == ad_GIBTYPE_METAL) {
			}
		}
		else if (E (G->self)->ad_gibtype == qk::ad_GIBTYPE_METAL)
		{
			// self.lip = random() * 3;
			t0 = qbi::random () * 3.0f;
			game::self ().set (&qfields::lip, t0);
			// if (self.lip < 1) self.noise = ad_GIBHIT1_METALSOUND;
			if (E (G->self)->lip < 1.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT1_METALSOUND));
				// else if (self.lip < 2) self.noise = ad_GIBHIT3_METALSOUND;
			}
			else if (E (G->self)->lip < 2.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT3_METALSOUND));
				// else self.noise = ad_GIBHIT5_METALSOUND;
			}
			else
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT5_METALSOUND));
				// else if (self.noise != "") {
			}
		}
		else if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
		{
			// self.lip = random() * 5;
			t0 = qbi::random () * 5.0f;
			game::self ().set (&qfields::lip, t0);
			// if (self.lip < 1) self.noise = ad_GIBHIT1_SOUND;
			if (E (G->self)->lip < 1.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT1_SOUND));
				// else if (self.lip < 2) self.noise = ad_GIBHIT2_SOUND;
			}
			else if (E (G->self)->lip < 2.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT2_SOUND));
				// else if (self.lip < 3) self.noise = ad_GIBHIT3_SOUND;
			}
			else if (E (G->self)->lip < 3.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT3_SOUND));
				// else if (self.lip < 4) self.noise = ad_GIBHIT4_SOUND;
			}
			else if (E (G->self)->lip < 4.0f)
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT4_SOUND));
				// else self.noise = ad_GIBHIT5_SOUND;
			}
			else
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_GIBHIT5_SOUND));
				// if (self.noise != "") sound(self, ad_CHAN_VOICE, self.noise, 1, self.volume);
			}
		}
	}
	if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), 1.0f, E (G->self)->volume);
	}
	// };
}

// ad/ad_ai_gibs.qc:418
void ad_ThrowGib (Ent self, float ad_gib_no, float ad_gib_qty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ThrowGib);
	float t0;
	int t1;
	glm::vec3 v0;
	// while (ad_gib_qty > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_gib_qty > 0.0f))
			break;
		// ad_gibitem = spawn();
		G->ad_gibitem = Ent (bi::spawn ().ofs ());
		// ad_gibitem.owner = self;
		G->ad_gibitem.set (&qfields::owner, self);
		// ad_gibitem.classname = "item_gib";
		G->ad_gibitem.set (&qfields::classname, qstr::item_gib);
		// ad_gibitem.ad_classtype = ad_CT_TEMPGIB;
		G->ad_gibitem.set (&qfields::ad_classtype, qk::ad_CT_TEMPGIB);
		// ad_gibitem.ad_classgroup = ad_CG_TEMPENT;
		G->ad_gibitem.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
		// ad_gibitem.frame = ad_gibitem.skin = 0;
		G->ad_gibitem.set (&qfields::skin, 0.0f);
		G->ad_gibitem.set (&qfields::frame, 0.0f);
		// if (self.ad_gib1dmg > 0) ad_gibitem.ad_gib1dmg = self.ad_gib1dmg;
		if (self->ad_gib1dmg > 0.0f)
		{
			G->ad_gibitem.set (&qfields::ad_gib1dmg, self->ad_gib1dmg);
		}
		// if (self.ad_gib1exp > 0) ad_gibitem.ad_gib1exp = self.ad_gib1exp;
		if (self->ad_gib1exp > 0.0f)
		{
			G->ad_gibitem.set (&qfields::ad_gib1exp, self->ad_gib1exp);
		}
		// if (self.ad_gibtype) ad_gibitem.ad_gibtype = self.ad_gibtype;
		if (self->ad_gibtype != 0.0f)
		{
			G->ad_gibitem.set (&qfields::ad_gibtype, self->ad_gibtype);
		}
		// if (ad_ext_dppart) ad_DPP_blood_trail(ad_gibitem);
		if (G->ad_ext_dppart != 0.0f)
		{
			qc::ad_DPP_blood_trail (G->ad_gibitem);
		}
		// if (ad_gib_no == 1) {
		switch (qcpp_case (ad_gib_no))
		{
			case 1:
				// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB1_STONE;
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB1_STONE));
					// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB1_POISON;
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB1_POISON));
					// else ad_gibitem.mdl = ad_GIB1_BLOOD;
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB1_BLOOD));
					// else if (ad_gib_no == 2) {
				}
				break;
			case 2:
				// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB2_STONE;
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB2_STONE));
					// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB2_POISON;
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB2_POISON));
					// else ad_gibitem.mdl = ad_GIB2_BLOOD;
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB2_BLOOD));
					// else if (ad_gib_no == 3) {
				}
				break;
			case 3:
				// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB3_STONE;
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB3_STONE));
					// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB3_POISON;
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB3_POISON));
					// else ad_gibitem.mdl = ad_GIB3_BLOOD;
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB3_BLOOD));
					// else if (ad_gib_no == 4) {
				}
				break;
			case 4:
				// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB4_STONE;
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB4_STONE));
					// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB4_POISON;
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB4_POISON));
					// else ad_gibitem.mdl = ad_GIB4_BLOOD;
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB4_BLOOD));
					// else if (ad_gib_no == 5) {
				}
				break;
			case 5:
				// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB5_STONE;
				if ((self->ad_gibtype == qk::ad_GIBTYPE_STONE) && G->ad_gibstone)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB5_STONE));
					// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB5_POISON;
				}
				else if ((self->ad_gibtype == qk::ad_GIBTYPE_POISON) && G->ad_gibpoison)
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB5_POISON));
					// else ad_gibitem.mdl = ad_GIB5_BLOOD;
				}
				else
				{
					G->ad_gibitem.set (&qfields::mdl, game::Str (G->ad_GIB5_BLOOD));
					// else if (ad_gib_no == 11) {
				}
				break;
			case 11:
				// ad_gibitem.mdl = self.ad_gib1mdl;
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib1mdl);
				// if (self.ad_gib1sound == ad_GIB_IMPACT_CUSTOM) ad_gibitem.noise = self.ad_gib1soundx;
				if (self->ad_gib1sound == qk::ad_GIB_IMPACT_CUSTOM)
				{
					G->ad_gibitem.set (&qfields::noise, self->ad_gib1soundx);
					// else ad_gibitem.weapon = self.ad_gib1sound;
				}
				else
				{
					G->ad_gibitem.set (&qfields::weapon, self->ad_gib1sound);
					// if (self.ad_gib1skin > 0) ad_gibitem.skin = self.ad_gib1skin;
				}
				if (self->ad_gib1skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib1skin);
				}
				// if (self.ad_gib1frame > 0) ad_gibitem.frame = rint(random()*self.ad_gib1frame);
				if (self->ad_gib1frame > 0.0f)
				{
					F (OFS_RETURN) = qbi::random ();
					F (OFS_RETURN) = qbi::rint (F (OFS_RETURN) * self->ad_gib1frame);
					G->ad_gibitem.set (&qfields::frame, F (OFS_RETURN));
				}
				// if (!(ad_CheckZeroVector(self.ad_gib1origin))) ad_gibitem.oldorigin = self.ad_gib1origin;
				t0 = qc::ad_CheckZeroVector (self->ad_gib1origin);
				if (!QI (t0))
				{
					G->ad_gibitem.set (&qfields::oldorigin, self->ad_gib1origin);
				}
				// else if (ad_gib_no == 12) {
				break;
			case 12:
				// ad_gibitem.mdl = self.ad_gib2mdl;
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib2mdl);
				// if (self.ad_gib2sound == ad_GIB_IMPACT_CUSTOM) ad_gibitem.noise = self.ad_gib2soundx;
				if (self->ad_gib2sound == qk::ad_GIB_IMPACT_CUSTOM)
				{
					G->ad_gibitem.set (&qfields::noise, self->ad_gib2soundx);
					// else ad_gibitem.weapon = self.ad_gib2sound;
				}
				else
				{
					G->ad_gibitem.set (&qfields::weapon, self->ad_gib2sound);
					// if (self.ad_gib2skin > 0) ad_gibitem.skin = self.ad_gib2skin;
				}
				if (self->ad_gib2skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib2skin);
				}
				// if (self.ad_gib2frame > 0) ad_gibitem.frame = rint(random()*self.ad_gib2frame);
				if (self->ad_gib2frame > 0.0f)
				{
					F (OFS_RETURN) = qbi::random ();
					F (OFS_RETURN) = qbi::rint (F (OFS_RETURN) * self->ad_gib2frame);
					G->ad_gibitem.set (&qfields::frame, F (OFS_RETURN));
				}
				// if (!(ad_CheckZeroVector(self.ad_gib2origin))) ad_gibitem.oldorigin = self.ad_gib2origin;
				t0 = qc::ad_CheckZeroVector (self->ad_gib2origin);
				if (!QI (t0))
				{
					G->ad_gibitem.set (&qfields::oldorigin, self->ad_gib2origin);
				}
				// else if (ad_gib_no == 13) {
				break;
			case 13:
				// ad_gibitem.mdl = self.ad_gib3mdl;
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib3mdl);
				// if (self.ad_gib3sound == ad_GIB_IMPACT_CUSTOM) ad_gibitem.noise = self.ad_gib3soundx;
				if (self->ad_gib3sound == qk::ad_GIB_IMPACT_CUSTOM)
				{
					G->ad_gibitem.set (&qfields::noise, self->ad_gib3soundx);
					// else ad_gibitem.weapon = self.ad_gib3sound;
				}
				else
				{
					G->ad_gibitem.set (&qfields::weapon, self->ad_gib3sound);
					// if (self.ad_gib3skin > 0) ad_gibitem.skin = self.ad_gib3skin;
				}
				if (self->ad_gib3skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib3skin);
				}
				// if (self.ad_gib3frame > 0) ad_gibitem.frame = rint(random()*self.ad_gib3frame);
				if (self->ad_gib3frame > 0.0f)
				{
					F (OFS_RETURN) = qbi::random ();
					F (OFS_RETURN) = qbi::rint (F (OFS_RETURN) * self->ad_gib3frame);
					G->ad_gibitem.set (&qfields::frame, F (OFS_RETURN));
				}
				// if (!(ad_CheckZeroVector(self.ad_gib3origin))) ad_gibitem.oldorigin = self.ad_gib3origin;
				t0 = qc::ad_CheckZeroVector (self->ad_gib3origin);
				if (!QI (t0))
				{
					G->ad_gibitem.set (&qfields::oldorigin, self->ad_gib3origin);
				}
				// else if (ad_gib_no == 14) {
				break;
			case 14:
				// ad_gibitem.mdl = self.ad_gib4mdl;
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib4mdl);
				// if (self.ad_gib4skin > 0) ad_gibitem.skin = self.ad_gib4skin;
				if (self->ad_gib4skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib4skin);
				}
				// else if (ad_gib_no == 15) {
				break;
			case 15:
				// ad_gibitem.mdl = self.ad_gib5mdl;
				G->ad_gibitem.set (&qfields::mdl, self->ad_gib5mdl);
				// if (self.ad_gib5skin > 0) ad_gibitem.skin = self.ad_gib5skin;
				if (self->ad_gib5skin > 0.0f)
				{
					G->ad_gibitem.set (&qfields::skin, self->ad_gib5skin);
				}
				// else if (ad_gib_no == 25) {
				break;
			case 25:
				// ad_gibitem.mdl = self.ad_headmdl;
				G->ad_gibitem.set (&qfields::mdl, self->ad_headmdl);
				// ad_gibitem.skin = self.skin;
				G->ad_gibitem.set (&qfields::skin, self->skin);
				break;
		}
		// if (self.ad_gibpartstyle > 0) {
		if (self->ad_gibpartstyle > 0.0f)
		{
			// if (self.ad_gibpartbase > 0) ad_gibitem.ad_gibpartbase = self.ad_gibpartbase;
			if (self->ad_gibpartbase > 0.0f)
			{
				G->ad_gibitem.set (&qfields::ad_gibpartbase, self->ad_gibpartbase);
				// else ad_gibitem.ad_gibpartbase = 1;
			}
			else
			{
				G->ad_gibitem.set (&qfields::ad_gibpartbase, 1.0f);
				// if (self.ad_gibpartrnd > 0) ad_gibitem.ad_gibpartrnd = self.ad_gibpartrnd;
			}
			if (self->ad_gibpartrnd > 0.0f)
			{
				G->ad_gibitem.set (&qfields::ad_gibpartrnd, self->ad_gibpartrnd);
				// else ad_gibitem.ad_gibpartrnd = 1;
			}
			else
			{
				G->ad_gibitem.set (&qfields::ad_gibpartrnd, 1.0f);
				// if (self.ad_gibpartlife > 0) ad_gibitem.ad_gibpartlife = self.ad_gibpartlife;
			}
			if (self->ad_gibpartlife > 0.0f)
			{
				G->ad_gibitem.set (&qfields::ad_gibpartlife, self->ad_gibpartlife);
				// else ad_gibitem.ad_gibpartlife = 0.5;
			}
			else
			{
				G->ad_gibitem.set (&qfields::ad_gibpartlife, 0.5f);
				// if (self.ad_gibpartchance > 0) ad_gibitem.ad_gibpartchance = self.ad_gibpartchance;
			}
			if (self->ad_gibpartchance > 0.0f)
			{
				G->ad_gibitem.set (&qfields::ad_gibpartchance, self->ad_gibpartchance);
				// else ad_gibitem.ad_gibpartchance = 0.5;
			}
			else
			{
				G->ad_gibitem.set (&qfields::ad_gibpartchance, 0.5f);
				// ad_gibitem.ad_gibpartoffset = self.ad_gibpartoffset;
			}
			G->ad_gibitem.set (&qfields::ad_gibpartoffset, self->ad_gibpartoffset);
			// ad_gibitem.ad_gibpartstyle = self.ad_gibpartstyle;
			G->ad_gibitem.set (&qfields::ad_gibpartstyle, self->ad_gibpartstyle);
		}
		// if (self.ad_gibAnimfinal > 0) {
		if (self->ad_gibAnimfinal > 0.0f)
		{
			// ad_gibitem.ad_walkframe = 0;
			G->ad_gibitem.set (&qfields::ad_walkframe, 0.0f);
			// ad_gibitem.ad_gibAnimstart = self.ad_gibAnimstart;
			G->ad_gibitem.set (&qfields::ad_gibAnimstart, self->ad_gibAnimstart);
			// ad_gibitem.ad_gibAnimfinal = self.ad_gibAnimfinal;
			G->ad_gibitem.set (&qfields::ad_gibAnimfinal, self->ad_gibAnimfinal);
			// ad_gibitem.ad_gibAnimTimer = time + self.ad_gibAnimTimer + random()*(self.ad_gibAnimTimer*2);
			t0 = G->time + self->ad_gibAnimTimer;
			F (OFS_RETURN) = qbi::random ();
			t0 = t0 + (F (OFS_RETURN) * (self->ad_gibAnimTimer * 2.0f));
			G->ad_gibitem.set (&qfields::ad_gibAnimTimer, t0);
		}
		// ad_gibitem.movetype = ad_MOVETYPE_BOUNCE;
		G->ad_gibitem.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		// ad_gibitem.solid = ad_SOLID_TRIGGER;
		G->ad_gibitem.set (&qfields::solid, qk::SOLID_TRIGGER);
		// setmodel (ad_gibitem, ad_gibitem.mdl);
		bi::setmodel (G->ad_gibitem, E (G->ad_gibitem)->mdl);
		// if (!(ad_CheckZeroVector(self.ad_gibmins)))
		t0 = qc::ad_CheckZeroVector (self->ad_gibmins);
		if (!QI (t0))
		{
			// setsize (ad_gibitem, self.ad_gibmins, self.ad_gibmaxs);
			bi::setsize (G->ad_gibitem, self->ad_gibmins, self->ad_gibmaxs);
			// else setsize (ad_gibitem, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		else
		{
			bi::setsize (G->ad_gibitem, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
			// if (ad_gib_no < 10) ad_gibitem.frame = rint(random()*9);
		}
		if (ad_gib_no < 10.0f)
		{
			F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
			G->ad_gibitem.set (&qfields::frame, F (OFS_RETURN));
		}
		// if (ad_gib_no == 25) {
		if (ad_gib_no == 25.0f)
		{
			// ad_gibitem.oldorigin = self.origin;
			G->ad_gibitem.set (&qfields::oldorigin, self->origin);
			// setorigin(ad_gibitem, ad_gibitem.oldorigin);
			bi::setorigin (G->ad_gibitem, E (G->ad_gibitem)->oldorigin);
			// ad_gibitem.velocity_x = 50 * ad_crandom();
			t0 = 50.0f * qc::ad_crandom ();
			QSETF (G->ad_gibitem, fld::velocity_x, 466333, t0);
			// ad_gibitem.velocity_y = 50 * ad_crandom();
			t0 = 50.0f * qc::ad_crandom ();
			QSETF (G->ad_gibitem, fld::velocity_y, 466337, t0);
			// ad_gibitem.velocity_z = 200 + 100 * random();
			t0 = 100.0f * qbi::random ();
			QSETF (G->ad_gibitem, fld::velocity_z, 466342, 200.0f + t0);
			// ad_gibitem.avelocity = '0 0 0';
			G->ad_gibitem.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// ad_gibitem.avelocity_y = 200 + random() * 200;
			t0 = qbi::random () * 200.0f;
			QSETF (G->ad_gibitem, fld::avelocity_y, 466349, 200.0f + t0);
			// ad_gibitem.angles_y = ad_gibitem.ideal_yaw = random() * 360;
			t0 = qbi::random () * 360.0f;
			G->ad_gibitem.set (&qfields::ideal_yaw, t0);
			QSETF (G->ad_gibitem, fld::angles_y, 466355, t0);
			// else {
			// if (self.ad_classtype == ad_CT_MISCGIBF) ad_gibitem.oldorigin = self.origin;
		}
		else
		{
			if (self->ad_classtype == qk::ad_CT_MISCGIBF)
			{
				G->ad_gibitem.set (&qfields::oldorigin, self->origin);
			}
			// if (ad_CheckZeroVector(ad_gibitem.oldorigin)) {
			t0 = qc::ad_CheckZeroVector (E (G->ad_gibitem)->oldorigin) != 0.0f;
			if (QI (t0))
			{
				// ad_gibitem.oldorigin_x = ad_crandom()*(self.ad_bbmaxs_x*0.75);
				F (OFS_RETURN) = qc::ad_crandom ();
				QSETF (G->ad_gibitem, fld::oldorigin, 466372, F (OFS_RETURN) * (self->ad_bbmaxs.x * 0.75f));
				// ad_gibitem.oldorigin_y = ad_crandom()*(self.ad_bbmaxs_y*0.75);
				F (OFS_RETURN) = qc::ad_crandom ();
				t1 = QCPP_ADDRESS (G->ad_gibitem, fld::oldorigin_y, 466378);
				QCPP_STOREP (t1, QI (F (OFS_RETURN) * (self->ad_bbmaxs.y * 0.75f)));
				// if (self.ad_bbmaxs_z == 0 && self.ad_bbmins_z == 0) ad_gibitem.oldorigin_z = 0;
				t0 = self->ad_bbmaxs.z == 0.0f;
				if (QI (t0))
				{
					t1 = QI (self->ad_bbmins.z == 0.0f);
				}
				if (t0 && QF (t1))
				{
					QSETF (G->ad_gibitem, fld::oldorigin_z, 466387, 0.0f);
				}
				// if (self.ad_bbmaxs_z < 8)
				if (self->ad_bbmaxs.z < 8.0f)
				{
					// ad_gibitem.oldorigin_z = 0 - (((self.ad_bbmaxs_z-self.ad_bbmins_z)*0.5)*random());
					t0 = (self->ad_bbmaxs.z - self->ad_bbmins.z) * 0.5f;
					t0 = t0 * qbi::random ();
					QSETF (G->ad_gibitem, fld::oldorigin_z, 466399, 0.0f - t0);
					// else ad_gibitem.oldorigin_z = (random()*self.ad_bbmaxs_z)-12;
				}
				else
				{
					F (OFS_RETURN) = qbi::random ();
					QSETF (G->ad_gibitem, fld::oldorigin_z, 466406, (F (OFS_RETURN) * self->ad_bbmaxs.z) + -12.0f);
					// ad_gibitem.oldorigin = ad_gibitem.oldorigin + self.origin + self.ad_gib_ofs;
				}
				v0 = E (G->ad_gibitem)->oldorigin + self->origin;
				G->ad_gibitem.set (&qfields::oldorigin, v0 + self->ad_gib_ofs);
			}
			// setorigin(ad_gibitem, ad_gibitem.oldorigin);
			bi::setorigin (G->ad_gibitem, E (G->ad_gibitem)->oldorigin);
			// ad_gibitem.velocity = ad_DirectionForDamage(self.health);
			QSETV (OFS_RETURN, qc::ad_DirectionForDamage (self, self->health));
			QSETV3 (G->ad_gibitem, fld::velocity_x, 466420, QV (OFS_RETURN));
			// ad_gibitem.angles_y = ad_gibitem.ideal_yaw = random() * 360;
			t0 = qbi::random () * 360.0f;
			G->ad_gibitem.set (&qfields::ideal_yaw, t0);
			QSETF (G->ad_gibitem, fld::angles_y, 466426, t0);
			// if (ad_gib_no < 10) ad_gibitem.avelocity = ad_vecrand(100,200,ad_FALSE);
			if (ad_gib_no < 10.0f)
			{
				QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
				QSETV3 (G->ad_gibitem, fld::avelocity, 466434, QV (OFS_RETURN));
				// else ad_gibitem.avelocity = ad_crandom() * '0 300 0';
			}
			else
			{
				v0 = qc::ad_crandom () * glm::vec3 (0.0f, 300.0f, 0.0f);
				G->ad_gibitem.set (&qfields::avelocity, v0);
				// if (pointcontents(ad_gibitem.oldorigin) == ad_CONTENT_WATER) {
			}
		}
		if (bi::pointcontents (E (G->ad_gibitem)->oldorigin) == qk::CONTENT_WATER)
		{
			// ad_gibitem.gravity = 0.35;
			G->ad_gibitem.set (&qfields::gravity, 0.349999994f);
			// ad_gibitem.velocity_z = 0;
			QSETF (G->ad_gibitem, fld::velocity_z, 466447, 0.0f);
		}
		// ad_gibitem.touch = ad_TouchGib;
		G->ad_gibitem.set (&qfields::touch, G->ad_TouchGib);
		// ad_gibitem.nextthink = time + ad_GIB_FADETIME + random() * ad_GIB_FADETIME;
		t0 = G->time + qk::ad_GIB_FADETIME;
		F (OFS_RETURN) = qbi::random ();
		t0 = t0 + (F (OFS_RETURN) * qk::ad_GIB_FADETIME);
		G->ad_gibitem.set (&qfields::nextthink, t0);
		// ad_gibitem.ad_pain_finished = ad_gibitem.nextthink;
		G->ad_gibitem.set (&qfields::ad_pain_finished, E (G->ad_gibitem)->nextthink);
		// ad_gibitem.think = ad_RemoveGib;
		G->ad_gibitem.set (&qfields::think, G->ad_RemoveGib);
		// VR_AD_GibThrown(ad_gibitem, ad_gib_no);
		qc::VR_AD_GibThrown (self, G->ad_gibitem, ad_gib_no);
		// ad_gib_qty = ad_gib_qty - 1;
		ad_gib_qty = ad_gib_qty - 1.0f;
	}
	// }
	// };
}

// ad/ad_ai_gibs.qc:628
void ad_monster_ThrowGib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ThrowGib);
	int t0;
	// self.ad_gibbed = ad_TRUE;  // Monster has offical gone to pieces ;)
	game::self ().set (&qfields::ad_gibbed, 1.0f);
	// VR_AD_Gibbed();
	qc::VR_AD_Gibbed (game::self ());
	// if (self.ad_classgroup == ad_CG_ZOMBIE)
	if (E (G->self)->ad_classgroup == qk::ad_CG_ZOMBIE)
	{
		// sound (self, ad_CHAN_VOICE, "zombie/z_gib.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::zombie_z_gib_wav, 1.0f, qk::ATTN_NORM);
		// else if (self.ad_gibtype == ad_GIBTYPE_STONE)
	}
	else if (E (G->self)->ad_gibtype == qk::ad_GIBTYPE_STONE)
	{
		// sound(self, ad_CHAN_VOICE, ad_GIB_SOUND_SDEATH, 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB_SOUND_SDEATH), 1.0f, qk::ATTN_NORM);
		// else {
		// self.lip = random() * 4;
	}
	else
	{
		t0 = QI (qbi::random () * 4.0f);
		game::self ().set (&qfields::lip, QF (t0));
		// if (self.lip < 1) sound (self, ad_CHAN_VOICE, ad_GIB1_SOUND, 1, ad_ATTN_NORM);
		if (E (G->self)->lip < 1.0f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB1_SOUND), 1.0f, qk::ATTN_NORM);
			// else if (self.lip < 2) sound (self, ad_CHAN_VOICE, ad_GIB3_SOUND, 1, ad_ATTN_NORM);
		}
		else if (E (G->self)->lip < 2.0f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB3_SOUND), 1.0f, qk::ATTN_NORM);
			// else {
			// if (self.ad_blockudeath) sound (self, ad_CHAN_VOICE, ad_GIB5_SOUND, 1, ad_ATTN_NORM);
		}
		else if (E (G->self)->ad_blockudeath != 0.0f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB5_SOUND), 1.0f, qk::ATTN_NORM);
			// else sound (self, ad_CHAN_VOICE, ad_GIB_SOUND_UDEATH, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_GIB_SOUND_UDEATH), 1.0f, qk::ATTN_NORM);
			// if (self.ad_th_gibdie) { self.ad_th_gibdie(); return; }
		}
	}
	if (E (G->self)->ad_th_gibdie)
	{
		QCALLD (E (G->self)->ad_th_gibdie);
		return;
	}
	// if (self.ad_gib1mdl != "") ad_ThrowGib(11, 1);
	if (QI (QCPP_SNE (E (G->self)->ad_gib1mdl, qstr::empty)))
	{
		qc::ad_ThrowGib (game::self (), 11.0f, 1.0f);
	}
	// if (self.ad_gib2mdl != "") ad_ThrowGib(12, 1);
	if (QI (QCPP_SNE (E (G->self)->ad_gib2mdl, qstr::empty)))
	{
		qc::ad_ThrowGib (game::self (), 12.0f, 1.0f);
	}
	// if (self.ad_gib3mdl != "") ad_ThrowGib(13, 1);
	if (QI (QCPP_SNE (E (G->self)->ad_gib3mdl, qstr::empty)))
	{
		qc::ad_ThrowGib (game::self (), 13.0f, 1.0f);
	}
	// if (self.ad_gib4mdl != "") ad_ThrowGib(14, 1);
	if (QI (QCPP_SNE (E (G->self)->ad_gib4mdl, qstr::empty)))
	{
		qc::ad_ThrowGib (game::self (), 14.0f, 1.0f);
	}
	// if (self.ad_classtype == ad_CT_MONDEMON) {
	if (E (G->self)->ad_classtype == qk::ad_CT_MONDEMON)
	{
		// ad_ThrowGib(4, 1 + rint(random()*2));
		t0 = QI (1.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 3 + rint(random()*2));
		t0 = QI (3.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONDROLE) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONDROLE)
	{
		// ad_ThrowGib(4, 2 + rint(random()*2));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 4 + rint(random()*2));
		t0 = QI (4.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classtype ==  ad_CT_MONDOG) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONDOG)
	{
		// ad_ThrowGib(4, 1 + rint(random()*3));
		t0 = QI (1.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 1 + rint(random()*2));
		t0 = QI (1.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONWRAITH) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONWRAITH)
	{
		// ad_ThrowGib(4, 3 + rint(random()*2));
		t0 = QI (3.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONSHAL) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONSHAL)
	{
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONGOLEM) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONGOLEM)
	{
		// ad_ThrowGib(11, 4 + rint(random()*2));
		t0 = QI (4.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 11.0f, QF (t0));
		// ad_ThrowGib(12, 8 + rint(random()*2));
		t0 = QI (8.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 12.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONSCORPION) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONSCORPION)
	{
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classgroup == ad_CG_SPIDER) {
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_SPIDER)
	{
		// ad_ThrowGib(4, rint(random()*3));
		qc::ad_ThrowGib (game::self (), 4.0f, qbi::rint (qbi::random () * 3.0f));
		// ad_ThrowGib(11, rint(random()*2));
		qc::ad_ThrowGib (game::self (), 11.0f, qbi::rint (qbi::random () * 2.0f));
		// else if (self.ad_classtype ==  ad_CT_MONELF) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONELF)
	{
		// ad_ThrowGib(4, 3 + rint(random()*3));
		t0 = QI (3.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONSANTA) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONSANTA)
	{
		// ad_ThrowGib(3, 1);
		qc::ad_ThrowGib (game::self (), 3.0f, 1.0f);
		// ad_ThrowGib(4, 8 + rint(random()*4));
		t0 = QI (8.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 4 + rint(random()*2));
		t0 = QI (4.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// ad_ThrowGib(13, 8 + rint(random()*4));
		t0 = QI (8.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 13.0f, QF (t0));
		// else if (self.ad_classgroup == ad_CG_FISH) {
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_FISH)
	{
		// ad_ThrowGib(4, 3 + rint(random()*3));
		t0 = QI (3.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 1);
		qc::ad_ThrowGib (game::self (), 5.0f, 1.0f);
		// else if (self.ad_classtype == ad_CT_MONBOIL) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONBOIL)
	{
		// ad_ThrowGib(3, 1 + rint(random()*2));
		t0 = QI (1.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 3.0f, QF (t0));
		// ad_ThrowGib(4, 4 + rint(random()*2));
		t0 = QI (4.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(4, 5 + rint(random()*3));
		t0 = QI (5.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// else if (self.ad_classgroup == ad_CG_ZOMBIE) {
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_ZOMBIE)
	{
		// ad_ThrowGib(4, 3 + rint(random()*3));
		t0 = QI (3.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 1 + rint(random()*2));
		t0 = QI (1.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classgroup == ad_CG_OGRE) {
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_OGRE)
	{
		// ad_ThrowGib(4, 1 + rint(random()*3));
		t0 = QI (1.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classgroup == ad_CG_DCAPTAIN) {
	}
	else if (E (G->self)->ad_classgroup == qk::ad_CG_DCAPTAIN)
	{
		// ad_ThrowGib(3, 1);
		qc::ad_ThrowGib (game::self (), 3.0f, 1.0f);
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONGARGOYLE) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONGARGOYLE)
	{
		// ad_ThrowGib(4, 2 + rint(random()*3));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 1 + rint(random()*2));
		t0 = QI (1.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONGAUNT) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONGAUNT)
	{
		// ad_ThrowGib(4, 3 + rint(random()*2));
		t0 = QI (3.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONWIZARD) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONWIZARD)
	{
		// ad_ThrowGib(4, 3 + rint(random()*3));
		t0 = QI (3.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// else if (self.ad_classtype == ad_CT_MONSHAM) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONSHAM)
	{
		// ad_ThrowGib(3, 1);
		qc::ad_ThrowGib (game::self (), 3.0f, 1.0f);
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 2 + rint(random()*4));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classtype ==  ad_CT_MONBOGLORD) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONBOGLORD)
	{
		// ad_ThrowGib(4, 5 + rint(random()*5));
		t0 = QI (5.0f + qbi::rint (qbi::random () * 5.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 10 + rint(random()*10));
		t0 = QI (10.0f + qbi::rint (qbi::random () * 10.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else if (self.ad_classtype ==  ad_CT_MONMINOTAUR) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONMINOTAUR)
	{
		// ad_ThrowGib(3, 1);
		qc::ad_ThrowGib (game::self (), 3.0f, 1.0f);
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 2 + rint(random()*4));
		t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// else {
		// if (self.ad_blockudeath) {
	}
	else
	{
		if (E (G->self)->ad_blockudeath != 0.0f)
		{
			// ad_ThrowGib(3, rint(random()*2));
			qc::ad_ThrowGib (game::self (), 3.0f, qbi::rint (qbi::random () * 2.0f));
			// else if (random()<0.5) ad_ThrowGib(2, 1);
		}
		else
		{
			t0 = QI (qbi::random () < 0.5f);
			if (t0)
			{
				qc::ad_ThrowGib (game::self (), 2.0f, 1.0f);
			}
			// ad_ThrowGib(4, 3 + rint(random()*3));
		}
		t0 = QI (3.0f + qbi::rint (qbi::random () * 3.0f));
		qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
		// ad_ThrowGib(5, 1 + rint(random()*1));
		t0 = QI (1.0f + qbi::rint (qbi::random ()));
		qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
		// if (self.ad_headmdl != "") {
	}
	if (QI (QCPP_SNE (E (G->self)->ad_headmdl, qstr::empty)))
	{
		// if (self.max_health == ad_MON_NOGIBVELOCITY)
		if (E (G->self)->max_health == qk::ad_MON_NOGIBVELOCITY)
		{
			// ad_ThrowGib(4, rint(random()*4));
			qc::ad_ThrowGib (game::self (), 4.0f, qbi::rint (qbi::random () * 4.0f));
			// else ad_ThrowGib(25, 1);
		}
		else
		{
			qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
			// ad_entity_hide (self);
		}
	}
	qc::ad_entity_hide (G->self);
	// };
}

// ad/ad_ai_gibs.qc:794
void ad_monster_check_gib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_check_gib);
	float t0;
	// if (self.ad_gibhealth == ad_MON_NEVERGIB) return;
	if (E (G->self)->ad_gibhealth == qk::ad_MON_NEVERGIB)
	{
		return;
	}
	// if (self.ad_touchedvoid) { ad_entity_hide(self); return; }
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	// if (self.ad_gibbed) return;
	if (E (G->self)->ad_gibbed != 0.0f)
	{
		return;
	}
	// if (self.ad_gibondeath) self.health = self.ad_gibhealth;
	if (E (G->self)->ad_gibondeath != 0.0f)
	{
		game::self ().set (&qfields::health, E (G->self)->ad_gibhealth);
	}
	// if ( self.health < (self.ad_gibhealth + 1) || self.ad_gibondeath) {
	t0 = E (G->self)->health < (E (G->self)->ad_gibhealth + 1.0f);
	if (t0 || E (G->self)->ad_gibondeath)
	{
		// ad_monster_ThrowGib();
		qc::ad_monster_ThrowGib ();
		// ad_monster_gibrandomizer();
		qc::ad_monster_gibrandomizer ();
	}
	// };
}

// ad/ad_ai_gibs.qc:821
void ad_monster_flrbody_gib (Ent ad_onflr, float ad_impactdmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_flrbody_gib);
	int ad_tself, ad_tother;
	// ad_onflr.ad_bodyonflr = ad_string_null; // no more body gibbing
	ad_onflr.set (&qfields::ad_bodyonflr, G->ad_string_null);
	// ad_tself = self; ad_tother = other; // save self/other
	ad_tself = G->self.ofs ();
	ad_tother = G->other.ofs ();
	// self = ad_onflr; other = ad_tself; // switch around
	G->self = ad_onflr;
	G->other = Ent (ad_tself);
	// if (ad_onflr.ad_classgroup == ad_CG_ZOMBIE) {
	if (E (ad_onflr)->ad_classgroup == qk::ad_CG_ZOMBIE)
	{
		// self.health = 0;
		game::self ().set (&qfields::health, 0.0f);
		// ad_Killed(ad_onflr, ad_tself);
		qc::ad_Killed (ad_onflr, Ent (ad_tself));
		// else {
		// self.max_health = ad_MON_NOGIBVELOCITY; // use minimal velocity
	}
	else
	{
		game::self ().set (&qfields::max_health, qk::ad_MON_NOGIBVELOCITY);
		// ad_monster_ThrowGib();   // throw parts
		qc::ad_monster_ThrowGib ();
		// self = ad_tself; other = ad_tother; // switch back
	}
	G->self = Ent (ad_tself);
	G->other = Ent (ad_tother);
	// ad_SpawnBlood (ad_onflr, ad_onflr.origin, '0 0 50', ad_impactdmg*4);
	qc::ad_SpawnBlood (ad_onflr, E (ad_onflr)->origin, glm::vec3 (0.0f, 0.0f, 50.0f), ad_impactdmg * 4.0f);
	// if (ad_onflr.ad_bodyonflrtrig) ad_trigger_strs(ad_onflr.ad_bodyonflrtrig,self);
	if (E (ad_onflr)->ad_bodyonflrtrig.id ())
	{
		qc::ad_trigger_strs (E (ad_onflr)->ad_bodyonflrtrig, G->self);
	}
	// ad_entity_hide(ad_onflr);
	qc::ad_entity_hide (ad_onflr);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_precache_stonegibs ()
{
	float* const qg = qcvm->globals;
	qc::ad_precache_stonegibs ();
	QCPP_DONEG ();
}
void ad_precache_poisongibs ()
{
	float* const qg = qcvm->globals;
	qc::ad_precache_poisongibs ();
	QCPP_DONEG ();
}
void ad_precache_bloodgibs ()
{
	float* const qg = qcvm->globals;
	qc::ad_precache_bloodgibs ();
	QCPP_DONEG ();
}
void ad_check_gibsound ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_check_gibsound (F (OFS_PARM0));
}
void ad_DPP_blood_trail ()
{
	float* const qg = qcvm->globals;
	qc::ad_DPP_blood_trail (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_DirectionForDamage ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_DirectionForDamage (game::self (), F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void ad_RemoveGib ()
{
	float* const qg = qcvm->globals;
	qc::ad_RemoveGib (game::self ());
	QCPP_DONEG ();
}
void ad_CheckFloorGib ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckFloorGib (game::self ());
	QCPP_DONEG ();
}
void ad_TouchGib ()
{
	float* const qg = qcvm->globals;
	qc::ad_TouchGib ();
	QCPP_DONEG ();
}
void ad_ThrowGib ()
{
	float* const qg = qcvm->globals;
	qc::ad_ThrowGib (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_monster_ThrowGib ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ThrowGib ();
	QCPP_DONEG ();
}
void ad_monster_check_gib ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_check_gib ();
	QCPP_DONEG ();
}
void ad_monster_flrbody_gib ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_flrbody_gib (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
} // namespace qct
