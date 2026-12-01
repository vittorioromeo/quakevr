// ad_client_debuff.cpp -- the game code of QuakeC's ad/ad_client_debuff.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_client_debuff.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_burning_qty = 3896;
constexpr int ad_burning_time = 3895;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ResetDebuffScreen = 10346;
constexpr int ad_ResetDebuffBurning = 10347;
constexpr int ad_ResetDebuffRotting = 10348;
constexpr int ad_ResetDebuffPoisoned = 10349;
constexpr int ad_ResetDebuffBleeding = 10350;
constexpr int ad_ResetDebuffSystem = 10351;
constexpr int ad_ClientDeBuff = 10352;
constexpr int ad_BleedDeBuff = 10353;
constexpr int ad_RotDeBuff = 10354;
constexpr int ad_BurnDeBuff = 10355;
constexpr int ad_PoisonDeBuff = 10356;
constexpr int ad_ApplyFireDmg = 10357;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player_pain1_wav {56805}; // "player/pain1.wav"
constexpr game::StrImm player_pain2_wav {56806}; // "player/pain2.wav"
constexpr game::StrImm player_pain3_wav {56807}; // "player/pain3.wav"
constexpr game::StrImm player_pain4_wav {56808}; // "player/pain4.wav"
constexpr game::StrImm player_pain5_wav {56809}; // "player/pain5.wav"
constexpr game::StrImm player_pain6_wav {56810}; // "player/pain6.wav"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm v_cshift {67775}; // "v_cshift "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_client_debuff.qc:62
void ad_ResetDebuffScreen (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetDebuffScreen);
	// ad_targ.ad_cshift_upd = ad_FALSE;
	ad_targ.set (&qfields::ad_cshift_upd, 0.0f);
	// ad_targ.ad_cshift_time = ad_LARGE_TIMER;
	ad_targ.set (&qfields::ad_cshift_time, G->ad_LARGE_TIMER);
	// VR_AD_Tint(ad_targ, '0 0 0', 0, 0);
	qc::VR_AD_Tint (ad_targ, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// ad_targ.ad_cshift_col = '0 0 0';
	ad_targ.set (&qfields::ad_cshift_col, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ad_targ.ad_cshift_den = 0;
	ad_targ.set (&qfields::ad_cshift_den, 0.0f);
	// };
}

// ad/ad_client_debuff.qc:71
void ad_ResetDebuffBurning (Ent ad_targ)
{
	const FnFrame frame (fnum::ad_ResetDebuffBurning);
	// { ad_targ.ad_burning = ad_targ.ad_burning_qty = 0; };
	ad_targ.set (&qfields::ad_burning_qty, 0.0f);
	ad_targ.set (&qfields::ad_burning, 0.0f);
}

// ad/ad_client_debuff.qc:73
void ad_ResetDebuffRotting (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetDebuffRotting);
	int t0;
	// ad_targ.ad_rotting = 0;
	ad_targ.set (&qfields::ad_rotting, 0.0f);
	// if (ad_targ.health > ad_targ.max_health) ad_targ.health = ad_targ.max_health;
	if (E (ad_targ)->health > E (ad_targ)->max_health)
	{
		ad_targ.set (&qfields::health, E (ad_targ)->max_health);
	}
	// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_SUPERHEALTH);
	t0 = QI (E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_));
	ad_targ.set (&qfields::items, QF (t0));
	// };
}

// ad/ad_client_debuff.qc:81
void ad_ResetDebuffPoisoned (Ent ad_targ)
{
	const FnFrame frame (fnum::ad_ResetDebuffPoisoned);
	// { ad_targ.ad_poisoned = ad_targ.ad_poisoned_qty = 0; };
	ad_targ.set (&qfields::ad_poisoned_qty, 0.0f);
	ad_targ.set (&qfields::ad_poisoned, 0.0f);
}

// ad/ad_client_debuff.qc:84
void ad_ResetDebuffBleeding (Ent ad_targ)
{
	const FnFrame frame (fnum::ad_ResetDebuffBleeding);
	// { ad_targ.ad_bleeding = ad_targ.ad_bleeding_qty = 0; };
	ad_targ.set (&qfields::ad_bleeding_qty, 0.0f);
	ad_targ.set (&qfields::ad_bleeding, 0.0f);
}

// ad/ad_client_debuff.qc:88
void ad_ResetDebuffSystem (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetDebuffSystem);
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// ad_ResetDebuffScreen(ad_targ);
	qc::ad_ResetDebuffScreen (ad_targ);
	// ad_ResetDebuffBurning(ad_targ);
	qc::ad_ResetDebuffBurning (ad_targ);
	// ad_ResetDebuffPoisoned(ad_targ);
	qc::ad_ResetDebuffPoisoned (ad_targ);
	// ad_ResetDebuffBleeding(ad_targ);
	qc::ad_ResetDebuffBleeding (ad_targ);
	// };
}

// ad/ad_client_debuff.qc:102
void ad_ClientDeBuff ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClientDeBuff);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (G->self)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_intermission_running > 0 || self.health < 1) {
	t0 = G->ad_intermission_running > 0.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->health < 1.0f;
	}
	if (t0 || t1)
	{
		// ad_ResetDebuffSystem(self);
		qc::ad_ResetDebuffSystem (G->self);
		// return;
		return;
	}
	// if (self.ad_burning) {
	if (E (G->self)->ad_burning != 0.0f)
	{
		// if (self.ad_burning_time < time) {
		if (E (G->self)->ad_burning_time < G->time)
		{
			// if (self.ad_burning_qty > 0) {
			if (E (G->self)->ad_burning_qty > 0.0f)
			{
				// self.ad_burning_time = time + 1;
				t1 = QF (QCPP_ADDRESS (G->self, fld::ad_burning_time, 484330));
				QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
				// if ((!self.ad_bleeding) && (!self.ad_poisoned)) {
				if (!E (G->self)->ad_bleeding && !E (G->self)->ad_poisoned)
				{
					// if (self.ad_debuff_sound < time) self.ad_debuff_sound = time + 1;
					if (E (G->self)->ad_debuff_sound < G->time)
					{
						game::self ().set (&qfields::ad_debuff_sound, G->time + 1.0f);
					}
					// self.ad_cshift_upd = ad_TRUE;  // Update screen colour
					game::self ().set (&qfields::ad_cshift_upd, G->TRUE_);
					// self.ad_cshift_time = -1;  // Update striaght away
					game::self ().set (&qfields::ad_cshift_time, -1.0f);
					// self.ad_cshift_col = ad_DEBUFF_BURN_COL;
					game::self ().set (&qfields::ad_cshift_col, G->ad_DEBUFF_BURN_COL);
					// self.ad_cshift_den = ad_DEBUFF_BURN_DEN;
					game::self ().set (&qfields::ad_cshift_den, G->TOOCLOSE_CHARMER_DISTANCE_);
					// self.ad_cshift_step = ad_DEBUFF_BURN_STEP;
					game::self ().set (&qfields::ad_cshift_step, G->MOVETYPE_BOUNCE_);
				}
				// self.ad_debuff_qty = ad_DEBUFF_BURN_DMG;
				game::self ().set (&qfields::ad_debuff_qty, G->TRUE_);
				// if (self.ad_burning_qty < self.ad_debuff_qty) self.ad_debuff_qty = self.ad_burning_qty;
				if (E (G->self)->ad_burning_qty < E (G->self)->ad_debuff_qty)
				{
					game::self ().set (&qfields::ad_debuff_qty, E (G->self)->ad_burning_qty);
				}
				// self.ad_burning_qty = self.ad_burning_qty - self.ad_debuff_qty;
				t0 = E (G->self)->ad_burning_qty - E (G->self)->ad_debuff_qty;
				t1 = QF (QCPP_ADDRESS (G->self, fld::ad_burning_qty, 484367));
				QCPP_STOREP (QI (t1), QI (t0));
				// ad_T_Damage (self, world, world, self.ad_debuff_qty, ad_NOARMOR);
				qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->ad_debuff_qty, G->VR_ATT_DAGGER_);
			}
			// if (self.waterlevel >= 2 || self.ad_burning_qty < 1) {
		}
		t0 = E (G->self)->waterlevel >= 2.0f;
		if (!QI (t0))
		{
			t1 = E (G->self)->ad_burning_qty < 1.0f;
		}
		if (t0 || t1)
		{
			// ad_ResetDebuffBurning(self);
			qc::ad_ResetDebuffBurning (G->self);
		}
		// if (self.ad_poisoned) {
	}
	if (E (G->self)->ad_poisoned != 0.0f)
	{
		// if (self.ad_poisoned_time < time) {
		if (E (G->self)->ad_poisoned_time < G->time)
		{
			// if (self.ad_poisoned_qty > 0) {
			if (E (G->self)->ad_poisoned_qty > 0.0f)
			{
				// self.ad_poisoned_time = time + 1;
				game::self ().set (&qfields::ad_poisoned_time, G->time + 1.0f);
				// if (!self.ad_bleeding) {
				if (!QI (E (G->self)->ad_bleeding))
				{
					// if (self.ad_debuff_sound < time) self.ad_debuff_sound = time + 1;
					if (E (G->self)->ad_debuff_sound < G->time)
					{
						game::self ().set (&qfields::ad_debuff_sound, G->time + 1.0f);
					}
					// self.ad_cshift_upd = ad_TRUE;  // Update screen colour
					game::self ().set (&qfields::ad_cshift_upd, G->TRUE_);
					// self.ad_cshift_time = -1;  // Update striaght away
					game::self ().set (&qfields::ad_cshift_time, -1.0f);
					// self.ad_cshift_col = ad_DEBUFF_POISON_COL;
					game::self ().set (&qfields::ad_cshift_col, G->ad_DEBUFF_POISON_COL);
					// self.ad_cshift_den = ad_DEBUFF_POISON_DEN;
					game::self ().set (&qfields::ad_cshift_den, G->VR_TD_FROM_);
					// self.ad_cshift_step = ad_DEBUFF_POISON_STEP;
					game::self ().set (&qfields::ad_cshift_step, G->AID_PLASMA_);
				}
				// self.ad_debuff_qty = ad_DEBUFF_POISON_DMG;
				game::self ().set (&qfields::ad_debuff_qty, G->TRUE_);
				// if (self.ad_poisoned_qty < self.ad_debuff_qty) self.ad_debuff_qty = self.ad_poisoned_qty;
				if (E (G->self)->ad_poisoned_qty < E (G->self)->ad_debuff_qty)
				{
					game::self ().set (&qfields::ad_debuff_qty, E (G->self)->ad_poisoned_qty);
				}
				// self.ad_poisoned_qty = self.ad_poisoned_qty - self.ad_debuff_qty;
				t0 = E (G->self)->ad_poisoned_qty - E (G->self)->ad_debuff_qty;
				game::self ().set (&qfields::ad_poisoned_qty, t0);
				// ad_T_Damage (self, world, world, self.ad_debuff_qty, ad_NOARMOR);
				qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->ad_debuff_qty, G->VR_ATT_DAGGER_);
			}
			// if (self.ad_poisoned_qty < 1) ad_ResetDebuffPoisoned(self);
		}
		if (E (G->self)->ad_poisoned_qty < 1.0f)
		{
			qc::ad_ResetDebuffPoisoned (G->self);
		}
		// if (self.ad_bleeding) {
	}
	if (E (G->self)->ad_bleeding != 0.0f)
	{
		// if (self.ad_bleeding_time < time) {
		if (E (G->self)->ad_bleeding_time < G->time)
		{
			// if (self.ad_bleeding_qty > 0) {
			if (E (G->self)->ad_bleeding_qty > 0.0f)
			{
				// self.ad_bleeding_time = time + 1;
				game::self ().set (&qfields::ad_bleeding_time, G->time + 1.0f);
				// if (self.ad_debuff_sound < time) self.ad_debuff_sound = time + 1;
				if (E (G->self)->ad_debuff_sound < G->time)
				{
					game::self ().set (&qfields::ad_debuff_sound, G->time + 1.0f);
				}
				// self.ad_cshift_upd = ad_TRUE;  // Update screen colour
				game::self ().set (&qfields::ad_cshift_upd, G->TRUE_);
				// self.ad_cshift_time = -1;  // Update striaght away
				game::self ().set (&qfields::ad_cshift_time, -1.0f);
				// self.ad_cshift_col = ad_DEBUFF_BLEED_COL;
				game::self ().set (&qfields::ad_cshift_col, G->ad_DEBUFF_BLEED_COL);
				// self.ad_cshift_den = ad_DEBUFF_BLEED_DEN;
				game::self ().set (&qfields::ad_cshift_den, G->VR_TD_FROM_);
				// self.ad_cshift_step = ad_DEBUFF_BLEED_STEP;
				game::self ().set (&qfields::ad_cshift_step, G->MOVETYPE_BOUNCE_);
				// if (self.ad_bleeding_qty < ad_map_bleedingdmg_y) self.ad_debuff_qty = self.ad_bleeding_qty;
				if (E (G->self)->ad_bleeding_qty < G->ad_map_bleedingdmg.y)
				{
					game::self ().set (&qfields::ad_debuff_qty, E (G->self)->ad_bleeding_qty);
					// else self.ad_debuff_qty = ad_map_bleedingdmg_y;
				}
				else
				{
					game::self ().set (&qfields::ad_debuff_qty, G->ad_map_bleedingdmg.y);
					// self.ad_bleeding_qty = self.ad_bleeding_qty - self.ad_debuff_qty;
				}
				t0 = E (G->self)->ad_bleeding_qty - E (G->self)->ad_debuff_qty;
				game::self ().set (&qfields::ad_bleeding_qty, t0);
				// self.health = self.health + self.ad_debuff_qty;
				t0 = E (G->self)->health + E (G->self)->ad_debuff_qty;
				game::self ().set (&qfields::health, t0);
				// if (self.health > self.max_health) self.health = self.max_health;
				if (E (G->self)->health > E (G->self)->max_health)
				{
					game::self ().set (&qfields::health, E (G->self)->max_health);
				}
				// if (self.health >= self.max_health || self.ad_bleeding_qty < 1) {
			}
		}
		t1 = E (G->self)->max_health;
		t0 = E (G->self)->health >= t1;
		if (!QI (t0))
		{
			t1 = E (G->self)->ad_bleeding_qty < 1.0f;
		}
		if (t0 || t1)
		{
			// ad_ResetDebuffBleeding(self);
			qc::ad_ResetDebuffBleeding (G->self);
		}
		// if (self.ad_rotting) {
	}
	if (E (G->self)->ad_rotting != 0.0f)
	{
		// if (self.ad_rotting_time < time) {
		if (E (G->self)->ad_rotting_time < G->time)
		{
			// if (self.health > self.max_health) {
			if (E (G->self)->health > E (G->self)->max_health)
			{
				// self.ad_rotting_time = time + 1;
				game::self ().set (&qfields::ad_rotting_time, G->time + 1.0f);
				// self.health = self.health - self.ad_rotting_qty;
				t0 = E (G->self)->health - E (G->self)->ad_rotting_qty;
				game::self ().set (&qfields::health, t0);
			}
			// if (self.health <= self.max_health) ad_ResetDebuffRotting(self);
		}
		if (E (G->self)->health <= E (G->self)->max_health)
		{
			qc::ad_ResetDebuffRotting (G->self);
		}
		// if (ad_cinematic_running) return;
	}
	if (G->ad_cinematic_running != 0.0f)
	{
		return;
	}
	// if (self.ad_cshift_upd) {
	if (E (G->self)->ad_cshift_upd != 0.0f)
	{
		// if (self.ad_debuff_sound > time) {
		if (E (G->self)->ad_debuff_sound > G->time)
		{
			// self.ad_debuff_sound = -1;  // Reset
			game::self ().set (&qfields::ad_debuff_sound, -1.0f);
			// if (self.flags & ad_FL_GODMODE || self.ad_invincible_finished >= time) {
			t0 = (float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			t1 = t0 != 0.0f;
			if (!QI (t1))
			{
				t1 = E (G->self)->ad_invincible_finished >= G->time;
			}
			if (t0 || t1)
			{
				// ad_PlayPentagramSound(self);
				qc::ad_PlayPentagramSound (G->self);
				// else {
				// if (self.ad_bleeding)
			}
			else if (E (G->self)->ad_bleeding != 0.0f)
			{
				// sound (self, ad_CHAN_VOICE, ad_SOUND_HEARTBEAT, 1, ad_ATTN_IDLE);
				qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (G->ad_SOUND_HEARTBEAT), 1.0f, G->VR_ATT_DAGGER_);
				// else if (self.ad_poisoned) {
			}
			else if (E (G->self)->ad_poisoned != 0.0f)
			{
				// if (random() < 0.5) sound (self, ad_CHAN_VOICE, "player/pain2.wav", 1, ad_ATTN_IDLE);
				t0 = qbi::random () < 0.5f;
				if (QI (t0))
				{
					qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_pain2_wav, 1.0f, G->VR_ATT_DAGGER_);
					// else sound (self, ad_CHAN_VOICE, "player/pain3.wav", 1, ad_ATTN_IDLE);
				}
				else
				{
					qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_pain3_wav, 1.0f, G->VR_ATT_DAGGER_);
					// else if (self.ad_burning) {
				}
			}
			else if (E (G->self)->ad_burning != 0.0f)
			{
				// if (random() < 0.5) sound (self, ad_CHAN_VOICE, "player/pain1.wav", 1, ad_ATTN_IDLE);
				t0 = qbi::random () < 0.5f;
				if (QI (t0))
				{
					qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_pain1_wav, 1.0f, G->VR_ATT_DAGGER_);
					// else sound (self, ad_CHAN_VOICE, "player/pain4.wav", 1, ad_ATTN_IDLE);
				}
				else
				{
					qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_pain4_wav, 1.0f, G->VR_ATT_DAGGER_);
					// if (self.ad_cshift_time < time) {
				}
			}
		}
		if (!(E (G->self)->ad_cshift_time < G->time))
		{
			return;
		}
		// if (self.ad_bleeding) ad_particle_debuff(self.origin, 16, rint(1+random()*4), ad_PARTICLE_BURST_RED);
		if (E (G->self)->ad_bleeding != 0.0f)
		{
			t0 = qbi::random () * 4.0f;
			qc::ad_particle_debuff (game::self (), E (G->self)->origin, 16.0f, qbi::rint (1.0f + t0), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (self.ad_poisoned) ad_particle_debuff(self.origin, 16, rint(1+random()*4), ad_PARTICLE_BURST_GREEN);
		}
		else if (E (G->self)->ad_poisoned != 0.0f)
		{
			t0 = qbi::random () * 4.0f;
			qc::ad_particle_debuff (game::self (), E (G->self)->origin, 16.0f, qbi::rint (1.0f + t0), G->VR_ATT_DAGGER_);
			// else if (self.ad_burning) ad_particle_debuff(self.origin, 16, rint(1+random()*4), ad_PARTICLE_BURST_YELLOW);
		}
		else if (E (G->self)->ad_burning != 0.0f)
		{
			t0 = qbi::random () * 4.0f;
			qc::ad_particle_debuff (game::self (), E (G->self)->origin, 16.0f, qbi::rint (1.0f + t0), G->TRUE_);
		}
		// self.ad_cshift_den = self.ad_cshift_den - self.ad_cshift_step;
		t0 = E (G->self)->ad_cshift_den - E (G->self)->ad_cshift_step;
		game::self ().set (&qfields::ad_cshift_den, t0);
		// if (self.ad_cshift_den < 1) ad_ResetDebuffScreen(self);
		if (E (G->self)->ad_cshift_den < 1.0f)
		{
			qc::ad_ResetDebuffScreen (G->self);
			// else {
			return;
		}
		// self.ad_cshift_time = time + 0.1;
		game::self ().set (&qfields::ad_cshift_time, G->time + 0.100000001f);
		// if ((self.items & ad_ALL_ITARTIFACTS) == 0) {
		if (!((float)((int)E (G->self)->items & (int)G->ad_ALL_ITARTIFACTS) == 0.0f))
		{
			return;
		}
		// if (VR_AD_Tint(self, self.ad_cshift_col, self.ad_cshift_den, 0)) return;
		t0 = qc::VR_AD_Tint (G->self, E (G->self)->ad_cshift_col, E (G->self)->ad_cshift_den, 0.0f) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// stuffcmd(self, "v_cshift ");
		qc::stuffcmd (G->self, qstr::v_cshift);
		// stuffcmd(self, ftos(rint(self.ad_cshift_col_x)));
		qc::stuffcmd (G->self, game::Str (QI (bi::ftos (qbi::rint (E (G->self)->ad_cshift_col.x)).bits ())));
		// stuffcmd(self, " ");
		qc::stuffcmd (G->self, qstr::space);
		// stuffcmd(self, ftos(rint(self.ad_cshift_col_y)));
		qc::stuffcmd (G->self, game::Str (QI (bi::ftos (qbi::rint (E (G->self)->ad_cshift_col.y)).bits ())));
		// stuffcmd(self, " ");
		qc::stuffcmd (G->self, qstr::space);
		// stuffcmd(self, ftos(rint(self.ad_cshift_col_z)));
		qc::stuffcmd (G->self, game::Str (QI (bi::ftos (qbi::rint (E (G->self)->ad_cshift_col.z)).bits ())));
		// stuffcmd(self, " ");
		qc::stuffcmd (G->self, qstr::space);
		// stuffcmd(self, ftos(rint(self.ad_cshift_den)));
		qc::stuffcmd (G->self, game::Str (QI (bi::ftos (qbi::rint (E (G->self)->ad_cshift_den)).bits ())));
		// stuffcmd(self, "\n");
		qc::stuffcmd (G->self, qstr::nl);
		// };
		return;
	}
	// else if (self.ad_cshift_time < time) ad_ResetDebuffScreen(self);
	if (E (G->self)->ad_cshift_time < G->time)
	{
		qc::ad_ResetDebuffScreen (G->self);
	}
	// };
}

// ad/ad_client_debuff.qc:299
void ad_BleedDeBuff (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BleedDeBuff);
	float ad_pain_type, t0;
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_targ.health <= ad_DEBUFF_BLEED_MIN) return;
	if (E (ad_targ)->health <= G->AID_LAVA_NAILS_)
	{
		return;
	}
	// if (ad_targ.ad_bleeding == ad_TRUE) {
	if (E (ad_targ)->ad_bleeding == G->TRUE_)
	{
		// ad_T_Damage (ad_targ, self, self, ad_DEBUFF_BLEED_MIN, ad_DAMARMOR);
		qc::ad_T_Damage (ad_targ, G->self, G->self, G->AID_LAVA_NAILS_, G->TRUE_);
		// return;
		return;
	}
	// if (ad_targ.items & (ad_IT_INVULNERABILITY | ad_IT_SUIT)) {
	if ((float)((int)E (ad_targ)->items & (int)3145728.0f) != 0.0f)
	{
		// ad_T_Damage (ad_targ, self, self, ad_DEBUFF_BLEED_DMG, ad_DAMARMOR);
		qc::ad_T_Damage (ad_targ, G->self, G->self, G->MOVETYPE_BOUNCE_, G->TRUE_);
		// return;
		return;
	}
	// ad_targ.ad_bleeding = ad_TRUE;
	ad_targ.set (&qfields::ad_bleeding, G->TRUE_);
	// ad_targ.ad_bleeding_time = time + ad_map_bleedingdmg_z;
	ad_targ.set (&qfields::ad_bleeding_time, G->time + G->ad_map_bleedingdmg.z);
	// ad_pain_type = rint(random() * 3);
	ad_pain_type = qbi::rint (qbi::random () * 3.0f);
	// if (ad_pain_type < 1) sound (ad_targ, ad_CHAN_VOICE, "player/pain4.wav", 1, ad_ATTN_NORM);
	if (ad_pain_type < 1.0f)
	{
		qc::sound (ad_targ, G->VR_ATT_DAGGER_, qstr::player_pain4_wav, 1.0f, G->TRUE_);
		// else if (ad_pain_type < 2) sound (ad_targ, ad_CHAN_VOICE, "player/pain5.wav", 1, ad_ATTN_NORM);
	}
	else if (ad_pain_type < 2.0f)
	{
		qc::sound (ad_targ, G->VR_ATT_DAGGER_, qstr::player_pain5_wav, 1.0f, G->TRUE_);
		// else sound (ad_targ, ad_CHAN_VOICE, "player/pain6.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (ad_targ, G->VR_ATT_DAGGER_, qstr::player_pain6_wav, 1.0f, G->TRUE_);
		// ad_targ.ad_bleeding_qty = ad_targ.health;
	}
	ad_targ.set (&qfields::ad_bleeding_qty, E (ad_targ)->health);
	// if (ad_targ.ad_bleeding_qty > ad_targ.max_health) ad_targ.ad_bleeding_qty = ad_targ.max_health;
	if (E (ad_targ)->ad_bleeding_qty > E (ad_targ)->max_health)
	{
		ad_targ.set (&qfields::ad_bleeding_qty, E (ad_targ)->max_health);
	}
	// ad_targ.health = rint(ad_targ.ad_bleeding_qty * ad_map_bleedingdmg_x);
	ad_targ.set (&qfields::health, qbi::rint (E (ad_targ)->ad_bleeding_qty * G->ad_map_bleedingdmg.x));
	// ad_targ.ad_bleeding_qty = ad_targ.ad_bleeding_qty - ad_targ.health;
	t0 = E (ad_targ)->ad_bleeding_qty - E (ad_targ)->health;
	ad_targ.set (&qfields::ad_bleeding_qty, t0);
	// ad_targ.ad_cshift_upd = ad_TRUE;  // Update screen colour
	ad_targ.set (&qfields::ad_cshift_upd, G->TRUE_);
	// ad_targ.ad_cshift_time = -1;  // Update striaght away
	ad_targ.set (&qfields::ad_cshift_time, -1.0f);
	// ad_targ.ad_cshift_col = ad_DEBUFF_START_BLEED_COL;
	ad_targ.set (&qfields::ad_cshift_col, G->ad_DEBUFF_START_BLEED_COL);
	// ad_targ.ad_cshift_den = ad_DEBUFF_START_BLEED_DEN;
	ad_targ.set (&qfields::ad_cshift_den, G->ad_SPEED_ROCSTEERDIS);
	// ad_targ.ad_cshift_step = ad_DEBUFF_START_BLEED_STEP;
	ad_targ.set (&qfields::ad_cshift_step, G->AID_PLASMA_);
	// };
}

// ad/ad_client_debuff.qc:344
void ad_RotDeBuff (Ent ad_targ, float ad_rotoverride)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RotDeBuff);
	// if ((ad_targ.flags & ad_FL_CLIENT) == ad_FALSE) return;
	if ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_) == G->cVR_OffHand)
	{
		return;
	}
	// ad_targ.ad_rotting = ad_TRUE;
	ad_targ.set (&qfields::ad_rotting, G->TRUE_);
	// if (ad_rotoverride <= 1) ad_targ.ad_rotting_qty = 1;
	if (ad_rotoverride <= 1.0f)
	{
		ad_targ.set (&qfields::ad_rotting_qty, 1.0f);
		// else ad_targ.ad_rotting_qty = ad_rotoverride;
	}
	else
	{
		ad_targ.set (&qfields::ad_rotting_qty, ad_rotoverride);
		// ad_targ.items = ad_targ.items | ad_IT_SUPERHEALTH;
	}
	ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_));
	// ad_targ.ad_rotting_time = time + 5;
	ad_targ.set (&qfields::ad_rotting_time, G->time + 5.0f);
	// };
}

// ad/ad_client_debuff.qc:363
void ad_BurnDeBuff (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BurnDeBuff);
	float ad_debuffqty, t0, t1;
	// if (VR_AD_BurnDebuff(ad_targ)) return;
	t0 = qc::VR_AD_BurnDebuff (self, ad_targ) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_targ.ad_burning_qty > ad_DEBUFF_BURN_MAX) return;
	if (E (ad_targ)->ad_burning_qty > G->MOVETYPE_BOUNCE_)
	{
		return;
	}
	// if ((ad_targ.flags & ad_FL_CLIENT) == ad_FALSE) return;
	if ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_) == G->cVR_OffHand)
	{
		return;
	}
	// if (ad_targ.waterlevel >= 3) return;
	if (E (ad_targ)->waterlevel >= 3.0f)
	{
		return;
	}
	// if (ad_targ.items & (ad_IT_INVULNERABILITY | ad_IT_SUIT)) return;
	if ((float)((int)E (ad_targ)->items & (int)3145728.0f) != 0.0f)
	{
		return;
	}
	// if (!ad_targ.ad_burning) {
	if (!QI (E (ad_targ)->ad_burning))
	{
		// ad_targ.ad_burning = ad_TRUE;
		ad_targ.set (&qfields::ad_burning, G->TRUE_);
		// ad_targ.ad_burning_time = -1;
		ad_targ.set (&qfields::ad_burning_time, -1.0f);
	}
	// ad_debuffqty = rint(5*ad_skill + 3 + 2*random());
	t0 = (5.0f * G->ad_skill) + 3.0f;
	t1 = 2.0f * qbi::random ();
	ad_debuffqty = qbi::rint (t0 + t1);
	// ad_targ.ad_burning_qty = ad_targ.ad_burning_qty + ad_debuffqty;
	ad_targ.set (&qfields::ad_burning_qty, E (ad_targ)->ad_burning_qty + ad_debuffqty);
	// if (ad_targ.ad_burning_qty > ad_DEBUFF_BURN_MAX) ad_targ.ad_burning_qty = ad_DEBUFF_BURN_MAX;
	if (E (ad_targ)->ad_burning_qty > G->MOVETYPE_BOUNCE_)
	{
		ad_targ.set (&qfields::ad_burning_qty, G->MOVETYPE_BOUNCE_);
	}
	// ad_targ.ad_cshift_upd = ad_TRUE;  // Update screen colour
	ad_targ.set (&qfields::ad_cshift_upd, G->TRUE_);
	// ad_targ.ad_cshift_time = -1;  // Update striaght away
	ad_targ.set (&qfields::ad_cshift_time, -1.0f);
	// ad_targ.ad_cshift_col = ad_DEBUFF_BURN_COL;
	ad_targ.set (&qfields::ad_cshift_col, G->ad_DEBUFF_BURN_COL);
	// ad_targ.ad_cshift_den = ad_DEBUFF_BURN_DEN;
	ad_targ.set (&qfields::ad_cshift_den, G->TOOCLOSE_CHARMER_DISTANCE_);
	// ad_targ.ad_cshift_step = ad_DEBUFF_BURN_STEP;
	ad_targ.set (&qfields::ad_cshift_step, G->MOVETYPE_BOUNCE_);
	// };
}

// ad/ad_client_debuff.qc:395
void ad_PoisonDeBuff (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PoisonDeBuff);
	float ad_debuffqty, t0, t1;
	// if ((ad_targ.flags & ad_FL_CLIENT) == ad_FALSE) return;
	if ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_) == G->cVR_OffHand)
	{
		return;
	}
	// if (ad_targ.items & (ad_IT_INVULNERABILITY | ad_IT_SUIT)) return;
	if ((float)((int)E (ad_targ)->items & (int)3145728.0f) != 0.0f)
	{
		return;
	}
	// if (ad_targ.ad_poisoned) return; // Only poison once
	if (E (ad_targ)->ad_poisoned != 0.0f)
	{
		return;
	}
	// ad_debuffqty = floor(ad_skill + 3 + 2*random());
	t0 = G->ad_skill + 3.0f;
	t1 = 2.0f * qbi::random ();
	ad_debuffqty = qbi::floor (t0 + t1);
	// if (ad_targ.ad_moditems & ad_IT_ARTAIRTANK) ad_debuffqty = floor(ad_debuffqty * 0.5);
	if ((float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		ad_debuffqty = qbi::floor (ad_debuffqty * 0.5f);
	}
	// if (ad_debuffqty > 0) {
	if (ad_debuffqty > 0.0f)
	{
		// ad_targ.ad_poisoned = ad_TRUE;
		ad_targ.set (&qfields::ad_poisoned, G->TRUE_);
		// ad_targ.ad_poisoned_time = -1;
		ad_targ.set (&qfields::ad_poisoned_time, -1.0f);
		// ad_targ.ad_poisoned_qty = ad_debuffqty;
		ad_targ.set (&qfields::ad_poisoned_qty, ad_debuffqty);
		// ad_targ.ad_cshift_upd = ad_TRUE;  // Update screen colour
		ad_targ.set (&qfields::ad_cshift_upd, G->TRUE_);
		// ad_targ.ad_cshift_time = -1;  // Update striaght away
		ad_targ.set (&qfields::ad_cshift_time, -1.0f);
		// ad_targ.ad_cshift_col = ad_DEBUFF_POISON_COL;
		ad_targ.set (&qfields::ad_cshift_col, G->ad_DEBUFF_POISON_COL);
		// ad_targ.ad_cshift_den = ad_DEBUFF_POISON_DEN;
		ad_targ.set (&qfields::ad_cshift_den, G->VR_TD_FROM_);
		// ad_targ.ad_cshift_step = ad_DEBUFF_POISON_STEP;
		ad_targ.set (&qfields::ad_cshift_step, G->AID_PLASMA_);
	}
	// };
}

// ad/ad_client_debuff.qc:425
void ad_ApplyFireDmg (Ent ad_targ, float ad_playdmg, float ad_mondmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ApplyFireDmg);
	float ad_reduction, ad_firedamage;
	// ad_reduction = 0.2 + ad_skill * 0.1;
	ad_reduction = 0.200000003f + (G->ad_skill * 0.100000001f);
	// if (ad_targ.flags & ad_FL_MONSTER) ad_firedamage = ad_mondmg;
	if ((float)((int)E (ad_targ)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		ad_firedamage = ad_mondmg;
		// else if (ad_targ.items & ad_IT_SUIT) ad_firedamage = rint(ad_playdmg * ad_reduction);
	}
	else if ((float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		ad_firedamage = qbi::rint (ad_playdmg * ad_reduction);
		// else ad_firedamage = ad_playdmg;
	}
	else
	{
		ad_firedamage = ad_playdmg;
		// ad_T_Damage (ad_targ, self, self.owner, ad_firedamage, ad_NOARMOR);
	}
	qc::ad_T_Damage (ad_targ, G->self, Ent (QI (E (G->self)->owner.bits ())), ad_firedamage, G->VR_ATT_DAGGER_);
	// ad_BurnDeBuff(ad_targ);
	qc::ad_BurnDeBuff (game::self (), ad_targ);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ResetDebuffScreen ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetDebuffScreen (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ResetDebuffBurning ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetDebuffBurning (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ResetDebuffRotting ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetDebuffRotting (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ResetDebuffPoisoned ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetDebuffPoisoned (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ResetDebuffBleeding ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetDebuffBleeding (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ResetDebuffSystem ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetDebuffSystem (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ClientDeBuff ()
{
	float* const qg = qcvm->globals;
	qc::ad_ClientDeBuff ();
	QCPP_DONEG ();
}
void ad_BleedDeBuff ()
{
	float* const qg = qcvm->globals;
	qc::ad_BleedDeBuff (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_RotDeBuff ()
{
	float* const qg = qcvm->globals;
	qc::ad_RotDeBuff (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_BurnDeBuff ()
{
	float* const qg = qcvm->globals;
	qc::ad_BurnDeBuff (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_PoisonDeBuff ()
{
	float* const qg = qcvm->globals;
	qc::ad_PoisonDeBuff (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ApplyFireDmg ()
{
	float* const qg = qcvm->globals;
	qc::ad_ApplyFireDmg (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
} // namespace qct
