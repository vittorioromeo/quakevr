// ad_client_debuff.cpp -- the game code of QuakeC's ad/ad_client_debuff.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_cshift_upd = 3880;
constexpr int ad_cshift_time = 3881;
constexpr int ad_cshift_col = 3882;
constexpr int ad_cshift_den = 3885;
constexpr int ad_burning_qty = 3896;
constexpr int ad_burning = 3894;
constexpr int ad_rotting = 3892;
constexpr int health = 48;
constexpr int items = 58;
constexpr int ad_poisoned_qty = 3899;
constexpr int ad_poisoned = 3897;
constexpr int ad_bleeding_qty = 3891;
constexpr int ad_bleeding = 3889;
constexpr int ad_burning_time = 3895;
constexpr int ad_debuff_sound = 3887;
constexpr int ad_cshift_step = 3886;
constexpr int ad_debuff_qty = 3888;
constexpr int ad_poisoned_time = 3898;
constexpr int ad_bleeding_time = 3890;
constexpr int ad_rotting_time = 3893;
constexpr int ad_rotting_qty = 3198;
} // namespace fld
namespace qb
{
constexpr int ftos = 23;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_client_debuff.qc:62
void ad_ResetDebuffScreen (int ad_targ)
{
	QCPP_ENTERF(10346, 9);
	// ad_targ.ad_cshift_upd = ad_FALSE;
	QSETF(ad_targ, fld::ad_cshift_upd, 484249, 0.0f);
	// ad_targ.ad_cshift_time = ad_LARGE_TIMER;
	QSETF(ad_targ, fld::ad_cshift_time, 484251, G->ad_LARGE_TIMER);
	// VR_AD_Tint(ad_targ, '0 0 0', 0, 0);
	qc::VR_AD_Tint(ad_targ, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// ad_targ.ad_cshift_col = '0 0 0';
	QSETV3(ad_targ, fld::ad_cshift_col, 484258, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_targ.ad_cshift_den = 0;
	QSETF(ad_targ, fld::ad_cshift_den, 484260, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:71
void ad_ResetDebuffBurning (int ad_targ)
{
	QCPP_ENTERF(10347, 5);
	// { ad_targ.ad_burning = ad_targ.ad_burning_qty = 0; };
	QSETF(ad_targ, fld::ad_burning_qty, 484263, 0.0f);
	QSETF(ad_targ, fld::ad_burning, 484265, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:73
void ad_ResetDebuffRotting (int ad_targ)
{
	QCPP_ENTERF(10348, 6);
	int t0;
	// ad_targ.ad_rotting = 0;
	QSETF(ad_targ, fld::ad_rotting, 484268, 0.0f);
	// if (ad_targ.health > ad_targ.max_health) ad_targ.health = ad_targ.max_health;
	if (E(ad_targ)->health > E(ad_targ)->max_health)
	{
		QSETF(ad_targ, fld::health, 484275, E(ad_targ)->max_health);
	}
	// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_SUPERHEALTH);
	t0 = QI(E(ad_targ)->items - (float)((int)E(ad_targ)->items & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_));
	QSETF(ad_targ, fld::items, 484281, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:81
void ad_ResetDebuffPoisoned (int ad_targ)
{
	QCPP_ENTERF(10349, 5);
	// { ad_targ.ad_poisoned = ad_targ.ad_poisoned_qty = 0; };
	QSETF(ad_targ, fld::ad_poisoned_qty, 484284, 0.0f);
	QSETF(ad_targ, fld::ad_poisoned, 484286, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:84
void ad_ResetDebuffBleeding (int ad_targ)
{
	QCPP_ENTERF(10350, 5);
	// { ad_targ.ad_bleeding = ad_targ.ad_bleeding_qty = 0; };
	QSETF(ad_targ, fld::ad_bleeding_qty, 484289, 0.0f);
	QSETF(ad_targ, fld::ad_bleeding, 484291, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:88
void ad_ResetDebuffSystem (int ad_targ)
{
	QCPP_ENTERF(10351, 3);
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// ad_ResetDebuffScreen(ad_targ);
	qc::ad_ResetDebuffScreen(ad_targ);
	// ad_ResetDebuffBurning(ad_targ);
	qc::ad_ResetDebuffBurning(ad_targ);
	// ad_ResetDebuffPoisoned(ad_targ);
	qc::ad_ResetDebuffPoisoned(ad_targ);
	// ad_ResetDebuffBleeding(ad_targ);
	qc::ad_ResetDebuffBleeding(ad_targ);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:102
void ad_ClientDeBuff ()
{
	QCPP_ENTERF(10352, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(G->self)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_intermission_running > 0 || self.health < 1) {
	t0 = G->ad_intermission_running > 0.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->health < 1.0f;
	}
	if (t0 || t1)
	{
		// ad_ResetDebuffSystem(self);
		qc::ad_ResetDebuffSystem(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_burning) {
	if (E(G->self)->ad_burning != 0.0f)
	{
		// if (self.ad_burning_time < time) {
		if (E(G->self)->ad_burning_time < G->time)
		{
			// if (self.ad_burning_qty > 0) {
			if (E(G->self)->ad_burning_qty > 0.0f)
			{
				// self.ad_burning_time = time + 1;
				t1 = QF(QCPP_ADDRESS(G->self, fld::ad_burning_time, 484330));
				QCPP_STOREP(QI(t1), QI(G->time + 1.0f));
				// if ((!self.ad_bleeding) && (!self.ad_poisoned)) {
				if (!E(G->self)->ad_bleeding && !E(G->self)->ad_poisoned)
				{
					// if (self.ad_debuff_sound < time) self.ad_debuff_sound = time + 1;
					if (E(G->self)->ad_debuff_sound < G->time)
					{
						QSETF(G->self, fld::ad_debuff_sound, 484343, G->time + 1.0f);
					}
					// self.ad_cshift_upd = ad_TRUE;  // Update screen colour
					QSETF(G->self, fld::ad_cshift_upd, 484345, G->TRUE_);
					// self.ad_cshift_time = -1;  // Update striaght away
					QSETF(G->self, fld::ad_cshift_time, 484347, -1.0f);
					// self.ad_cshift_col = ad_DEBUFF_BURN_COL;
					QSETV3(G->self, fld::ad_cshift_col, 484349, G->ad_DEBUFF_BURN_COL);
					// self.ad_cshift_den = ad_DEBUFF_BURN_DEN;
					QSETF(G->self, fld::ad_cshift_den, 484351, G->TOOCLOSE_CHARMER_DISTANCE_);
					// self.ad_cshift_step = ad_DEBUFF_BURN_STEP;
					QSETF(G->self, fld::ad_cshift_step, 484353, G->MOVETYPE_BOUNCE_);
				}
				// self.ad_debuff_qty = ad_DEBUFF_BURN_DMG;
				QSETF(G->self, fld::ad_debuff_qty, 484355, G->TRUE_);
				// if (self.ad_burning_qty < self.ad_debuff_qty) self.ad_debuff_qty = self.ad_burning_qty;
				if (E(G->self)->ad_burning_qty < E(G->self)->ad_debuff_qty)
				{
					QSETF(G->self, fld::ad_debuff_qty, 484362, E(G->self)->ad_burning_qty);
				}
				// self.ad_burning_qty = self.ad_burning_qty - self.ad_debuff_qty;
				t0 = E(G->self)->ad_burning_qty - E(G->self)->ad_debuff_qty;
				t1 = QF(QCPP_ADDRESS(G->self, fld::ad_burning_qty, 484367));
				QCPP_STOREP(QI(t1), QI(t0));
				// ad_T_Damage (self, world, world, self.ad_debuff_qty, ad_NOARMOR);
				qc::ad_T_Damage(G->self, G->world, G->world, E(G->self)->ad_debuff_qty, G->VR_ATT_DAGGER_);
			}
			// if (self.waterlevel >= 2 || self.ad_burning_qty < 1) {
		}
		t0 = E(G->self)->waterlevel >= 2.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_burning_qty < 1.0f;
		}
		if (t0 || t1)
		{
			// ad_ResetDebuffBurning(self);
			qc::ad_ResetDebuffBurning(G->self);
		}
		// if (self.ad_poisoned) {
	}
	if (E(G->self)->ad_poisoned != 0.0f)
	{
		// if (self.ad_poisoned_time < time) {
		if (E(G->self)->ad_poisoned_time < G->time)
		{
			// if (self.ad_poisoned_qty > 0) {
			if (E(G->self)->ad_poisoned_qty > 0.0f)
			{
				// self.ad_poisoned_time = time + 1;
				QSETF(G->self, fld::ad_poisoned_time, 484394, G->time + 1.0f);
				// if (!self.ad_bleeding) {
				if (!QI(E(G->self)->ad_bleeding))
				{
					// if (self.ad_debuff_sound < time) self.ad_debuff_sound = time + 1;
					if (E(G->self)->ad_debuff_sound < G->time)
					{
						QSETF(G->self, fld::ad_debuff_sound, 484402, G->time + 1.0f);
					}
					// self.ad_cshift_upd = ad_TRUE;  // Update screen colour
					QSETF(G->self, fld::ad_cshift_upd, 484404, G->TRUE_);
					// self.ad_cshift_time = -1;  // Update striaght away
					QSETF(G->self, fld::ad_cshift_time, 484406, -1.0f);
					// self.ad_cshift_col = ad_DEBUFF_POISON_COL;
					QSETV3(G->self, fld::ad_cshift_col, 484408, G->ad_DEBUFF_POISON_COL);
					// self.ad_cshift_den = ad_DEBUFF_POISON_DEN;
					QSETF(G->self, fld::ad_cshift_den, 484410, G->VR_TD_FROM_);
					// self.ad_cshift_step = ad_DEBUFF_POISON_STEP;
					QSETF(G->self, fld::ad_cshift_step, 484412, G->AID_PLASMA_);
				}
				// self.ad_debuff_qty = ad_DEBUFF_POISON_DMG;
				QSETF(G->self, fld::ad_debuff_qty, 484414, G->TRUE_);
				// if (self.ad_poisoned_qty < self.ad_debuff_qty) self.ad_debuff_qty = self.ad_poisoned_qty;
				if (E(G->self)->ad_poisoned_qty < E(G->self)->ad_debuff_qty)
				{
					QSETF(G->self, fld::ad_debuff_qty, 484421, E(G->self)->ad_poisoned_qty);
				}
				// self.ad_poisoned_qty = self.ad_poisoned_qty - self.ad_debuff_qty;
				t0 = E(G->self)->ad_poisoned_qty - E(G->self)->ad_debuff_qty;
				QSETF(G->self, fld::ad_poisoned_qty, 484426, t0);
				// ad_T_Damage (self, world, world, self.ad_debuff_qty, ad_NOARMOR);
				qc::ad_T_Damage(G->self, G->world, G->world, E(G->self)->ad_debuff_qty, G->VR_ATT_DAGGER_);
			}
			// if (self.ad_poisoned_qty < 1) ad_ResetDebuffPoisoned(self);
		}
		if (E(G->self)->ad_poisoned_qty < 1.0f)
		{
			qc::ad_ResetDebuffPoisoned(G->self);
		}
		// if (self.ad_bleeding) {
	}
	if (E(G->self)->ad_bleeding != 0.0f)
	{
		// if (self.ad_bleeding_time < time) {
		if (E(G->self)->ad_bleeding_time < G->time)
		{
			// if (self.ad_bleeding_qty > 0) {
			if (E(G->self)->ad_bleeding_qty > 0.0f)
			{
				// self.ad_bleeding_time = time + 1;
				QSETF(G->self, fld::ad_bleeding_time, 484449, G->time + 1.0f);
				// if (self.ad_debuff_sound < time) self.ad_debuff_sound = time + 1;
				if (E(G->self)->ad_debuff_sound < G->time)
				{
					QSETF(G->self, fld::ad_debuff_sound, 484455, G->time + 1.0f);
				}
				// self.ad_cshift_upd = ad_TRUE;  // Update screen colour
				QSETF(G->self, fld::ad_cshift_upd, 484457, G->TRUE_);
				// self.ad_cshift_time = -1;  // Update striaght away
				QSETF(G->self, fld::ad_cshift_time, 484459, -1.0f);
				// self.ad_cshift_col = ad_DEBUFF_BLEED_COL;
				QSETV3(G->self, fld::ad_cshift_col, 484461, G->ad_DEBUFF_BLEED_COL);
				// self.ad_cshift_den = ad_DEBUFF_BLEED_DEN;
				QSETF(G->self, fld::ad_cshift_den, 484463, G->VR_TD_FROM_);
				// self.ad_cshift_step = ad_DEBUFF_BLEED_STEP;
				QSETF(G->self, fld::ad_cshift_step, 484465, G->MOVETYPE_BOUNCE_);
				// if (self.ad_bleeding_qty < ad_map_bleedingdmg_y) self.ad_debuff_qty = self.ad_bleeding_qty;
				if (E(G->self)->ad_bleeding_qty < G->ad_map_bleedingdmg.y)
				{
					QSETF(G->self, fld::ad_debuff_qty, 484471, E(G->self)->ad_bleeding_qty);
					// else self.ad_debuff_qty = ad_map_bleedingdmg_y;
				}
				else
				{
					QSETF(G->self, fld::ad_debuff_qty, 484474, G->ad_map_bleedingdmg.y);
					// self.ad_bleeding_qty = self.ad_bleeding_qty - self.ad_debuff_qty;
				}
				t0 = E(G->self)->ad_bleeding_qty - E(G->self)->ad_debuff_qty;
				QSETF(G->self, fld::ad_bleeding_qty, 484479, t0);
				// self.health = self.health + self.ad_debuff_qty;
				t0 = E(G->self)->health + E(G->self)->ad_debuff_qty;
				QSETF(G->self, fld::health, 484484, t0);
				// if (self.health > self.max_health) self.health = self.max_health;
				if (E(G->self)->health > E(G->self)->max_health)
				{
					QSETF(G->self, fld::health, 484491, E(G->self)->max_health);
				}
				// if (self.health >= self.max_health || self.ad_bleeding_qty < 1) {
			}
		}
		t1 = E(G->self)->max_health;
		t0 = E(G->self)->health >= t1;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_bleeding_qty < 1.0f;
		}
		if (t0 || t1)
		{
			// ad_ResetDebuffBleeding(self);
			qc::ad_ResetDebuffBleeding(G->self);
		}
		// if (self.ad_rotting) {
	}
	if (E(G->self)->ad_rotting != 0.0f)
	{
		// if (self.ad_rotting_time < time) {
		if (E(G->self)->ad_rotting_time < G->time)
		{
			// if (self.health > self.max_health) {
			if (E(G->self)->health > E(G->self)->max_health)
			{
				// self.ad_rotting_time = time + 1;
				QSETF(G->self, fld::ad_rotting_time, 484514, G->time + 1.0f);
				// self.health = self.health - self.ad_rotting_qty;
				t0 = E(G->self)->health - E(G->self)->ad_rotting_qty;
				QSETF(G->self, fld::health, 484519, t0);
			}
			// if (self.health <= self.max_health) ad_ResetDebuffRotting(self);
		}
		if (E(G->self)->health <= E(G->self)->max_health)
		{
			qc::ad_ResetDebuffRotting(G->self);
		}
		// if (ad_cinematic_running) return;
	}
	if (G->ad_cinematic_running != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_cshift_upd) {
	if (E(G->self)->ad_cshift_upd != 0.0f)
	{
		// if (self.ad_debuff_sound > time) {
		if (E(G->self)->ad_debuff_sound > G->time)
		{
			// self.ad_debuff_sound = -1;  // Reset
			QSETF(G->self, fld::ad_debuff_sound, 484536, -1.0f);
			// if (self.flags & ad_FL_GODMODE || self.ad_invincible_finished >= time) {
			t0 = (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			t1 = t0 != 0.0f;
			if (!QI(t1))
			{
				t1 = E(G->self)->ad_invincible_finished >= G->time;
			}
			if (t0 || t1)
			{
				// ad_PlayPentagramSound(self);
				qc::ad_PlayPentagramSound(G->self);
				// else {
				// if (self.ad_bleeding)
			}
			else if (E(G->self)->ad_bleeding != 0.0f)
			{
				// sound (self, ad_CHAN_VOICE, ad_SOUND_HEARTBEAT, 1, ad_ATTN_IDLE);
				qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_HEARTBEAT, 1.0f, G->VR_ATT_DAGGER_);
				// else if (self.ad_poisoned) {
			}
			else if (E(G->self)->ad_poisoned != 0.0f)
			{
				// if (random() < 0.5) sound (self, ad_CHAN_VOICE, "player/pain2.wav", 1, ad_ATTN_IDLE);
				t0 = qbi::random() < 0.5f;
				if (QI(t0))
				{
					qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56806, "player/pain2.wav"), 1.0f, G->VR_ATT_DAGGER_);
					// else sound (self, ad_CHAN_VOICE, "player/pain3.wav", 1, ad_ATTN_IDLE);
				}
				else
				{
					qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56807, "player/pain3.wav"), 1.0f, G->VR_ATT_DAGGER_);
					// else if (self.ad_burning) {
				}
			}
			else if (E(G->self)->ad_burning != 0.0f)
			{
				// if (random() < 0.5) sound (self, ad_CHAN_VOICE, "player/pain1.wav", 1, ad_ATTN_IDLE);
				t0 = qbi::random() < 0.5f;
				if (QI(t0))
				{
					qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56805, "player/pain1.wav"), 1.0f, G->VR_ATT_DAGGER_);
					// else sound (self, ad_CHAN_VOICE, "player/pain4.wav", 1, ad_ATTN_IDLE);
				}
				else
				{
					qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56808, "player/pain4.wav"), 1.0f, G->VR_ATT_DAGGER_);
					// if (self.ad_cshift_time < time) {
				}
			}
		}
		if (!(E(G->self)->ad_cshift_time < G->time)) goto s484714;
		// if (self.ad_bleeding) ad_particle_debuff(self.origin, 16, rint(1+random()*4), ad_PARTICLE_BURST_RED);
		if (E(G->self)->ad_bleeding != 0.0f)
		{
			t0 = qbi::random() * 4.0f;
			F(OFS_RETURN) = qbi::rint(1.0f + t0);
			qc::ad_particle_debuff(E(G->self)->origin, 16.0f, F(OFS_RETURN), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (self.ad_poisoned) ad_particle_debuff(self.origin, 16, rint(1+random()*4), ad_PARTICLE_BURST_GREEN);
		}
		else if (E(G->self)->ad_poisoned != 0.0f)
		{
			t0 = qbi::random() * 4.0f;
			F(OFS_RETURN) = qbi::rint(1.0f + t0);
			qc::ad_particle_debuff(E(G->self)->origin, 16.0f, F(OFS_RETURN), G->VR_ATT_DAGGER_);
			// else if (self.ad_burning) ad_particle_debuff(self.origin, 16, rint(1+random()*4), ad_PARTICLE_BURST_YELLOW);
		}
		else if (E(G->self)->ad_burning != 0.0f)
		{
			t0 = qbi::random() * 4.0f;
			F(OFS_RETURN) = qbi::rint(1.0f + t0);
			qc::ad_particle_debuff(E(G->self)->origin, 16.0f, F(OFS_RETURN), G->TRUE_);
		}
		// self.ad_cshift_den = self.ad_cshift_den - self.ad_cshift_step;
		t0 = E(G->self)->ad_cshift_den - E(G->self)->ad_cshift_step;
		QSETF(G->self, fld::ad_cshift_den, 484642, t0);
		// if (self.ad_cshift_den < 1) ad_ResetDebuffScreen(self);
		if (E(G->self)->ad_cshift_den < 1.0f)
		{
			qc::ad_ResetDebuffScreen(G->self);
			// else {
			goto s484714;
		}
		// self.ad_cshift_time = time + 0.1;
		QSETF(G->self, fld::ad_cshift_time, 484651, G->time + 0.100000001f);
		// if ((self.items & ad_ALL_ITARTIFACTS) == 0) {
		if (!((float)((int)E(G->self)->items & (int)G->ad_ALL_ITARTIFACTS) == 0.0f)) goto s484714;
		// if (VR_AD_Tint(self, self.ad_cshift_col, self.ad_cshift_den, 0)) return;
		t0 = qc::VR_AD_Tint(G->self, E(G->self)->ad_cshift_col, E(G->self)->ad_cshift_den, 0.0f) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// stuffcmd(self, "v_cshift ");
		qc::stuffcmd(G->self, QSTR(67775, "v_cshift "));
		// stuffcmd(self, ftos(rint(self.ad_cshift_col_x)));
		QBUILTIN(qb::ftos, qbi::rint(E(G->self)->ad_cshift_col.x));
		qc::stuffcmd(G->self, QI(F(OFS_RETURN)));
		// stuffcmd(self, " ");
		qc::stuffcmd(G->self, QSTR(53739, " "));
		// stuffcmd(self, ftos(rint(self.ad_cshift_col_y)));
		QBUILTIN(qb::ftos, qbi::rint(E(G->self)->ad_cshift_col.y));
		qc::stuffcmd(G->self, QI(F(OFS_RETURN)));
		// stuffcmd(self, " ");
		qc::stuffcmd(G->self, QSTR(53739, " "));
		// stuffcmd(self, ftos(rint(self.ad_cshift_col_z)));
		QBUILTIN(qb::ftos, qbi::rint(E(G->self)->ad_cshift_col.z));
		qc::stuffcmd(G->self, QI(F(OFS_RETURN)));
		// stuffcmd(self, " ");
		qc::stuffcmd(G->self, QSTR(53739, " "));
		// stuffcmd(self, ftos(rint(self.ad_cshift_den)));
		QBUILTIN(qb::ftos, qbi::rint(E(G->self)->ad_cshift_den));
		qc::stuffcmd(G->self, QI(F(OFS_RETURN)));
		// stuffcmd(self, "\n");
		qc::stuffcmd(G->self, QSTR(53510, "\n"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_cshift_time < time) ad_ResetDebuffScreen(self);
	if (E(G->self)->ad_cshift_time < G->time)
	{
		qc::ad_ResetDebuffScreen(G->self);
	}
	// };
s484714:
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:299
void ad_BleedDeBuff (int ad_targ)
{
	QCPP_ENTERF(10353, 3);
	float ad_pain_type, t0;
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.health <= ad_DEBUFF_BLEED_MIN) return;
	if (E(ad_targ)->health <= G->AID_LAVA_NAILS_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_bleeding == ad_TRUE) {
	if (E(ad_targ)->ad_bleeding == G->TRUE_)
	{
		// ad_T_Damage (ad_targ, self, self, ad_DEBUFF_BLEED_MIN, ad_DAMARMOR);
		qc::ad_T_Damage(ad_targ, G->self, G->self, G->AID_LAVA_NAILS_, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.items & (ad_IT_INVULNERABILITY | ad_IT_SUIT)) {
	if ((float)((int)E(ad_targ)->items & (int)3145728.0f) != 0.0f)
	{
		// ad_T_Damage (ad_targ, self, self, ad_DEBUFF_BLEED_DMG, ad_DAMARMOR);
		qc::ad_T_Damage(ad_targ, G->self, G->self, G->MOVETYPE_BOUNCE_, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_targ.ad_bleeding = ad_TRUE;
	QSETF(ad_targ, fld::ad_bleeding, 484744, G->TRUE_);
	// ad_targ.ad_bleeding_time = time + ad_map_bleedingdmg_z;
	QSETF(ad_targ, fld::ad_bleeding_time, 484747, G->time + G->ad_map_bleedingdmg.z);
	// ad_pain_type = rint(random() * 3);
	ad_pain_type = qbi::rint(qbi::random() * 3.0f);
	// if (ad_pain_type < 1) sound (ad_targ, ad_CHAN_VOICE, "player/pain4.wav", 1, ad_ATTN_NORM);
	if (ad_pain_type < 1.0f)
	{
		qc::sound(ad_targ, G->VR_ATT_DAGGER_, QSTR(56808, "player/pain4.wav"), 1.0f, G->TRUE_);
		// else if (ad_pain_type < 2) sound (ad_targ, ad_CHAN_VOICE, "player/pain5.wav", 1, ad_ATTN_NORM);
	}
	else if (ad_pain_type < 2.0f)
	{
		qc::sound(ad_targ, G->VR_ATT_DAGGER_, QSTR(56809, "player/pain5.wav"), 1.0f, G->TRUE_);
		// else sound (ad_targ, ad_CHAN_VOICE, "player/pain6.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(ad_targ, G->VR_ATT_DAGGER_, QSTR(56810, "player/pain6.wav"), 1.0f, G->TRUE_);
		// ad_targ.ad_bleeding_qty = ad_targ.health;
	}
	QSETF(ad_targ, fld::ad_bleeding_qty, 484778, E(ad_targ)->health);
	// if (ad_targ.ad_bleeding_qty > ad_targ.max_health) ad_targ.ad_bleeding_qty = ad_targ.max_health;
	if (E(ad_targ)->ad_bleeding_qty > E(ad_targ)->max_health)
	{
		QSETF(ad_targ, fld::ad_bleeding_qty, 484785, E(ad_targ)->max_health);
	}
	// ad_targ.health = rint(ad_targ.ad_bleeding_qty * ad_map_bleedingdmg_x);
	F(OFS_RETURN) = qbi::rint(E(ad_targ)->ad_bleeding_qty * G->ad_map_bleedingdmg.x);
	QSETF(ad_targ, fld::health, 484790, F(OFS_RETURN));
	// ad_targ.ad_bleeding_qty = ad_targ.ad_bleeding_qty - ad_targ.health;
	t0 = E(ad_targ)->ad_bleeding_qty - E(ad_targ)->health;
	QSETF(ad_targ, fld::ad_bleeding_qty, 484795, t0);
	// ad_targ.ad_cshift_upd = ad_TRUE;  // Update screen colour
	QSETF(ad_targ, fld::ad_cshift_upd, 484797, G->TRUE_);
	// ad_targ.ad_cshift_time = -1;  // Update striaght away
	QSETF(ad_targ, fld::ad_cshift_time, 484799, -1.0f);
	// ad_targ.ad_cshift_col = ad_DEBUFF_START_BLEED_COL;
	QSETV3(ad_targ, fld::ad_cshift_col, 484801, G->ad_DEBUFF_START_BLEED_COL);
	// ad_targ.ad_cshift_den = ad_DEBUFF_START_BLEED_DEN;
	QSETF(ad_targ, fld::ad_cshift_den, 484803, G->ad_SPEED_ROCSTEERDIS);
	// ad_targ.ad_cshift_step = ad_DEBUFF_START_BLEED_STEP;
	QSETF(ad_targ, fld::ad_cshift_step, 484805, G->AID_PLASMA_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:344
void ad_RotDeBuff (int ad_targ, float ad_rotoverride)
{
	QCPP_ENTERF(10354, 4);
	// if ((ad_targ.flags & ad_FL_CLIENT) == ad_FALSE) return;
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_) == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// ad_targ.ad_rotting = ad_TRUE;
	QSETF(ad_targ, fld::ad_rotting, 484813, G->TRUE_);
	// if (ad_rotoverride <= 1) ad_targ.ad_rotting_qty = 1;
	if (ad_rotoverride <= 1.0f)
	{
		QSETF(ad_targ, fld::ad_rotting_qty, 484817, 1.0f);
		// else ad_targ.ad_rotting_qty = ad_rotoverride;
	}
	else
	{
		QSETF(ad_targ, fld::ad_rotting_qty, 484820, ad_rotoverride);
		// ad_targ.items = ad_targ.items | ad_IT_SUPERHEALTH;
	}
	QSETF(ad_targ, fld::items, 484824, (float)((int)E(ad_targ)->items | (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_));
	// ad_targ.ad_rotting_time = time + 5;
	QSETF(ad_targ, fld::ad_rotting_time, 484827, G->time + 5.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:363
void ad_BurnDeBuff (int ad_targ)
{
	QCPP_ENTERF(10355, 2);
	float ad_debuffqty, t0, t1;
	// if (VR_AD_BurnDebuff(ad_targ)) return;
	t0 = qc::VR_AD_BurnDebuff(ad_targ) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_burning_qty > ad_DEBUFF_BURN_MAX) return;
	if (E(ad_targ)->ad_burning_qty > G->MOVETYPE_BOUNCE_)
	{
		QCPP_LEAVE(); return;
	}
	// if ((ad_targ.flags & ad_FL_CLIENT) == ad_FALSE) return;
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_) == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.waterlevel >= 3) return;
	if (E(ad_targ)->waterlevel >= 3.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.items & (ad_IT_INVULNERABILITY | ad_IT_SUIT)) return;
	if ((float)((int)E(ad_targ)->items & (int)3145728.0f) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_targ.ad_burning) {
	if (!QI(E(ad_targ)->ad_burning))
	{
		// ad_targ.ad_burning = ad_TRUE;
		QSETF(ad_targ, fld::ad_burning, 484855, G->TRUE_);
		// ad_targ.ad_burning_time = -1;
		QSETF(ad_targ, fld::ad_burning_time, 484857, -1.0f);
	}
	// ad_debuffqty = rint(5*ad_skill + 3 + 2*random());
	t0 = (5.0f * G->ad_skill) + 3.0f;
	t1 = 2.0f * qbi::random();
	ad_debuffqty = qbi::rint(t0 + t1);
	// ad_targ.ad_burning_qty = ad_targ.ad_burning_qty + ad_debuffqty;
	QSETF(ad_targ, fld::ad_burning_qty, 484868, E(ad_targ)->ad_burning_qty + ad_debuffqty);
	// if (ad_targ.ad_burning_qty > ad_DEBUFF_BURN_MAX) ad_targ.ad_burning_qty = ad_DEBUFF_BURN_MAX;
	if (E(ad_targ)->ad_burning_qty > G->MOVETYPE_BOUNCE_)
	{
		QSETF(ad_targ, fld::ad_burning_qty, 484873, G->MOVETYPE_BOUNCE_);
	}
	// ad_targ.ad_cshift_upd = ad_TRUE;  // Update screen colour
	QSETF(ad_targ, fld::ad_cshift_upd, 484875, G->TRUE_);
	// ad_targ.ad_cshift_time = -1;  // Update striaght away
	QSETF(ad_targ, fld::ad_cshift_time, 484877, -1.0f);
	// ad_targ.ad_cshift_col = ad_DEBUFF_BURN_COL;
	QSETV3(ad_targ, fld::ad_cshift_col, 484879, G->ad_DEBUFF_BURN_COL);
	// ad_targ.ad_cshift_den = ad_DEBUFF_BURN_DEN;
	QSETF(ad_targ, fld::ad_cshift_den, 484881, G->TOOCLOSE_CHARMER_DISTANCE_);
	// ad_targ.ad_cshift_step = ad_DEBUFF_BURN_STEP;
	QSETF(ad_targ, fld::ad_cshift_step, 484883, G->MOVETYPE_BOUNCE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:395
void ad_PoisonDeBuff (int ad_targ)
{
	QCPP_ENTERF(10356, 4);
	float ad_debuffqty, t0, t1;
	// if ((ad_targ.flags & ad_FL_CLIENT) == ad_FALSE) return;
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_) == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.items & (ad_IT_INVULNERABILITY | ad_IT_SUIT)) return;
	if ((float)((int)E(ad_targ)->items & (int)3145728.0f) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_poisoned) return; // Only poison once
	if (E(ad_targ)->ad_poisoned != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_debuffqty = floor(ad_skill + 3 + 2*random());
	t0 = G->ad_skill + 3.0f;
	t1 = 2.0f * qbi::random();
	ad_debuffqty = qbi::floor(t0 + t1);
	// if (ad_targ.ad_moditems & ad_IT_ARTAIRTANK) ad_debuffqty = floor(ad_debuffqty * 0.5);
	if ((float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		ad_debuffqty = qbi::floor(ad_debuffqty * 0.5f);
	}
	// if (ad_debuffqty > 0) {
	if (ad_debuffqty > 0.0f)
	{
		// ad_targ.ad_poisoned = ad_TRUE;
		QSETF(ad_targ, fld::ad_poisoned, 484915, G->TRUE_);
		// ad_targ.ad_poisoned_time = -1;
		QSETF(ad_targ, fld::ad_poisoned_time, 484917, -1.0f);
		// ad_targ.ad_poisoned_qty = ad_debuffqty;
		QSETF(ad_targ, fld::ad_poisoned_qty, 484919, ad_debuffqty);
		// ad_targ.ad_cshift_upd = ad_TRUE;  // Update screen colour
		QSETF(ad_targ, fld::ad_cshift_upd, 484921, G->TRUE_);
		// ad_targ.ad_cshift_time = -1;  // Update striaght away
		QSETF(ad_targ, fld::ad_cshift_time, 484923, -1.0f);
		// ad_targ.ad_cshift_col = ad_DEBUFF_POISON_COL;
		QSETV3(ad_targ, fld::ad_cshift_col, 484925, G->ad_DEBUFF_POISON_COL);
		// ad_targ.ad_cshift_den = ad_DEBUFF_POISON_DEN;
		QSETF(ad_targ, fld::ad_cshift_den, 484927, G->VR_TD_FROM_);
		// ad_targ.ad_cshift_step = ad_DEBUFF_POISON_STEP;
		QSETF(ad_targ, fld::ad_cshift_step, 484929, G->AID_PLASMA_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_debuff.qc:425
void ad_ApplyFireDmg (int ad_targ, float ad_playdmg, float ad_mondmg)
{
	QCPP_ENTERF(10357, 6);
	float ad_reduction, ad_firedamage;
	// ad_reduction = 0.2 + ad_skill * 0.1;
	ad_reduction = 0.200000003f + (G->ad_skill * 0.100000001f);
	// if (ad_targ.flags & ad_FL_MONSTER) ad_firedamage = ad_mondmg;
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		ad_firedamage = ad_mondmg;
		// else if (ad_targ.items & ad_IT_SUIT) ad_firedamage = rint(ad_playdmg * ad_reduction);
	}
	else if ((float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		ad_firedamage = qbi::rint(ad_playdmg * ad_reduction);
		// else ad_firedamage = ad_playdmg;
	}
	else
	{
		ad_firedamage = ad_playdmg;
		// ad_T_Damage (ad_targ, self, self.owner, ad_firedamage, ad_NOARMOR);
	}
	qc::ad_T_Damage(ad_targ, G->self, QI(QF(E(G->self)->owner)), ad_firedamage, G->VR_ATT_DAGGER_);
	// ad_BurnDeBuff(ad_targ);
	qc::ad_BurnDeBuff(ad_targ);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ResetDebuffScreen ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetDebuffScreen (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ResetDebuffBurning ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetDebuffBurning (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ResetDebuffRotting ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetDebuffRotting (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ResetDebuffPoisoned ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetDebuffPoisoned (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ResetDebuffBleeding ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetDebuffBleeding (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ResetDebuffSystem ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetDebuffSystem (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ClientDeBuff ()
{
	float *const qg = qcvm->globals;
	qc::ad_ClientDeBuff ();
	QCPP_DONEG();
}
void ad_BleedDeBuff ()
{
	float *const qg = qcvm->globals;
	qc::ad_BleedDeBuff (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_RotDeBuff ()
{
	float *const qg = qcvm->globals;
	qc::ad_RotDeBuff (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_BurnDeBuff ()
{
	float *const qg = qcvm->globals;
	qc::ad_BurnDeBuff (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_PoisonDeBuff ()
{
	float *const qg = qcvm->globals;
	qc::ad_PoisonDeBuff (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ApplyFireDmg ()
{
	float *const qg = qcvm->globals;
	qc::ad_ApplyFireDmg (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
} // namespace qct
